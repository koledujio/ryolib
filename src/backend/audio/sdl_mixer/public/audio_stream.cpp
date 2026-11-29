#include "../private.h"

#include <SDL3/SDL_error.h>

const uint32_t MAX_BUFFER_FRAMES = 1024u * 1024u;
const uint32_t MAX_SAMPLE_RATE = 384000u;

bool _to_sdl(ryo::AudioFormat format, SDL_AudioFormat& result) {
    if (format == ryo::AUDIO_FORMAT_S16) {
        result = SDL_AUDIO_S16;
        return true;
    }

    if (format == ryo::AUDIO_FORMAT_F32) {
        result = SDL_AUDIO_F32;
        return true;
    }

    return false;
}

bool _valid_desc(const ryo::AudioEngine& engine, const ryo::AudioStreamDesc& desc, SDL_AudioFormat& format) {
    if (!engine.valid()) {
        ryo::error_set("Invalid audio engine");
        return false;
    }

    if (desc.sampleRate == 0 || desc.sampleRate > MAX_SAMPLE_RATE) {
        ryo::error_set("AudioStreamDesc.sampleRate is out of range");
        return false;
    }

    if (desc.channels == 0 || desc.channels > 8) {
        ryo::error_set("AudioStreamDesc.channels must be between 1 and 8");
        return false;
    }

    if (!_to_sdl(desc.format, format)) {
        ryo::error_set("Unsupported audio stream format");
        return false;
    }

    if (desc.bufferFrames == 0 || desc.bufferFrames > MAX_BUFFER_FRAMES) {
        ryo::error_set("AudioStreamDesc.bufferFrames is out of range");
        return false;
    }

    if (desc.volume < 0.0f) {
        ryo::error_set("AudioStreamDesc.volume is less than 0.0f");
        return false;
    }

    return true;
}

uint32_t _bytes_per_frame(SDL_AudioFormat format, uint16_t channels) {
    return static_cast<uint32_t>(SDL_AUDIO_BYTESIZE(format)) * channels;
}

void _destroy(ryo::InternalAudioStream* internal) {
    if (!internal)
        return;

    if (internal->track) {
        MIX_StopTrack(internal->track, 0);
        MIX_SetTrackAudioStream(internal->track, nullptr);
        MIX_DestroyTrack(internal->track);
    }

    if (internal->stream)
        SDL_DestroyAudioStream(internal->stream);

    delete internal;
}

namespace ryo {
    AudioStream::AudioStream(const AudioEngine& engine, AudioStreamDesc streamDesc) {
        SDL_AudioFormat format;
        if (!_valid_desc(engine, streamDesc, format))
            return;

        SDL_AudioSpec sourceSpec{};
        sourceSpec.format = format;
        sourceSpec.channels = streamDesc.channels;
        sourceSpec.freq = static_cast<int>(streamDesc.sampleRate);

        SDL_AudioSpec outputSpec{};
        if (!MIX_GetMixerFormat(engine.internal->mixer, &outputSpec)) {
            error_set("Failed to get audio mixer format: %s", SDL_GetError());
            return;
        }

        SDL_AudioStream* stream = SDL_CreateAudioStream(&sourceSpec, &outputSpec);
        if (!stream) {
            error_set("Failed to create audio stream: %s", SDL_GetError());
            return;
        }

        MIX_Track* track = MIX_CreateTrack(engine.internal->mixer);
        if (!track) {
            error_set("Failed to create track for audio stream: %s", SDL_GetError());
            SDL_DestroyAudioStream(stream);
            return;
        }

        if (!MIX_SetTrackAudioStream(track, stream)) {
            error_set("Failed to set audio stream on track: %s", SDL_GetError());
            MIX_DestroyTrack(track);
            SDL_DestroyAudioStream(stream);
            return;
        }

        MIX_SetTrackGain(track, streamDesc.volume);

        InternalAudioStream* intern = new InternalAudioStream;
        intern->stream = stream;
        intern->track = track;
        intern->format = format;
        intern->channels = streamDesc.channels;
        intern->bufferFrames = streamDesc.bufferFrames;

        internal = intern;
    }

    AudioStream::~AudioStream() {
        _destroy(internal);
    }

    AudioStream::AudioStream(AudioStream&& other) : internal(other.internal) {
        other.internal = nullptr;
    }

    AudioStream& AudioStream::operator=(AudioStream&& other) {
        if (this == &other)
            return *this;

        _destroy(internal);
        internal = other.internal;
        other.internal = nullptr;

        return *this;
    }

    bool AudioStream::valid() const {
        return internal != nullptr && internal->stream != nullptr && internal->track != nullptr;
    }

    uint32_t AudioStream::write(const void* frames, uint32_t frameCount) {
        if (!valid()) {
            error_set("Invalid audio stream");
            return 0;
        }

        if (!frames) {
            error_set("AudioStream.write frames is nullptr");
            return 0;
        }

        if (frameCount == 0)
            return 0;

        const uint32_t bytesPerFrame = _bytes_per_frame(internal->format, internal->channels);
        const int queuedBytes = SDL_GetAudioStreamQueued(internal->stream);

        if (queuedBytes < 0) {
            error_set("Failed to query audio stream queue: %s", SDL_GetError());
            return 0;
        }

        const uint32_t queuedFrames = static_cast<uint32_t>(queuedBytes) / bytesPerFrame;
        if (queuedFrames >= internal->bufferFrames)
            return 0;

        uint32_t framesToWrite = frameCount;
        const uint32_t frameSpace = internal->bufferFrames - queuedFrames;
        if (framesToWrite > frameSpace)
            framesToWrite = frameSpace;

        const int byteCount = static_cast<int>(framesToWrite * bytesPerFrame);
        if (!SDL_PutAudioStreamData(internal->stream, frames, byteCount)) {
            error_set("Failed to queue audio stream frames: %s", SDL_GetError());
            return 0;
        }

        return framesToWrite;
    }

    uint32_t AudioStream::available_get() const {
        if (!valid()) {
            error_set("Invalid audio stream");
            return 0;
        }

        const int queuedBytes = SDL_GetAudioStreamQueued(internal->stream);
        if (queuedBytes < 0) {
            error_set("Failed to query audio stream queue: %s", SDL_GetError());
            return 0;
        }

        return static_cast<uint32_t>(queuedBytes) / _bytes_per_frame(internal->format, internal->channels);
    }

    bool AudioStream::play() {
        if (!valid()) {
            error_set("Invalid audio stream");
            return false;
        }

        if (!MIX_StopTrack(internal->track, 0)) {
            error_set("Failed to stop audio stream: %s", SDL_GetError());
            return false;
        }

        if (!SDL_ClearAudioStream(internal->stream)) {
            error_set("Failed to clear audio stream: %s", SDL_GetError());
            return false;
        }

        if (!MIX_PlayTrack(internal->track, 0)) {
            error_set("Failed to play audio stream: %s", SDL_GetError());
            return false;
        }

        return true;
    }

    bool AudioStream::resume() {
        if (!valid()) {
            error_set("Invalid audio stream");
            return false;
        }

        if (MIX_TrackPlaying(internal->track))
            return true;

        if (!MIX_TrackPaused(internal->track))
            return play();

        if (!MIX_ResumeTrack(internal->track)) {
            error_set("Failed to resume audio stream: %s", SDL_GetError());
            return false;
        }

        return true;
    }

    bool AudioStream::pause() {
        if (!valid()) {
            error_set("Invalid audio stream");
            return false;
        }

        if (!MIX_TrackPlaying(internal->track))
            return true;

        if (!MIX_PauseTrack(internal->track)) {
            error_set("Failed to pause audio stream: %s", SDL_GetError());
            return false;
        }

        return true;
    }

    bool AudioStream::stop() {
        if (!valid()) {
            error_set("Invalid audio stream");
            return false;
        }

        if (!MIX_StopTrack(internal->track, 0)) {
            error_set("Failed to stop audio stream: %s", SDL_GetError());
            return false;
        }

        if (!SDL_ClearAudioStream(internal->stream)) {
            error_set("Failed to clear audio stream: %s", SDL_GetError());
            return false;
        }

        return true;
    }

    void AudioStream::volume_set(float volume) {
        if (!valid()) {
            error_set("Invalid audio stream");
            return;
        }

        if (volume < 0.0f) {
            error_set("Volume value is less than 0.0f");
            return;
        }

        MIX_SetTrackGain(internal->track, volume);
    }

    void AudioStream::clear() {
        if (!valid()) {
            error_set("Invalid audio stream");
            return;
        }

        if (!SDL_ClearAudioStream(internal->stream))
            error_set("Failed to clear audio stream: %s", SDL_GetError());
    }
}

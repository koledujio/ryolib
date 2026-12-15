#include "../private.h"

#include <SDL3/SDL_error.h>

const uint32_t MAX_BUFFER_FRAMES = 1024u * 1024u;
const uint32_t MAX_SAMPLE_RATE = 384000u;

bool _toSdl(ryo::AudioFormat format, SDL_AudioFormat& result) {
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

bool _validDesc(const ryo::AudioEngine& engine, const ryo::AudioStreamDesc& desc, SDL_AudioFormat& format) {
    if (!engine.valid()) {
        ryo::errorSet("Invalid audio engine");
        return false;
    }

    if (desc.sampleRate == 0 || desc.sampleRate > MAX_SAMPLE_RATE) {
        ryo::errorSet("AudioStreamDesc.sampleRate is out of range");
        return false;
    }

    if (desc.channels == 0 || desc.channels > 8) {
        ryo::errorSet("AudioStreamDesc.channels must be between 1 and 8");
        return false;
    }

    if (!_toSdl(desc.format, format)) {
        ryo::errorSet("Unsupported audio stream format");
        return false;
    }

    if (desc.bufferFrames == 0 || desc.bufferFrames > MAX_BUFFER_FRAMES) {
        ryo::errorSet("AudioStreamDesc.bufferFrames is out of range");
        return false;
    }

    if (desc.volume < 0.0f) {
        ryo::errorSet("AudioStreamDesc.volume is less than 0.0f");
        return false;
    }

    return true;
}

uint32_t _bytesPerFrame(SDL_AudioFormat format, uint16_t channels) {
    return static_cast<uint32_t>(SDL_AUDIO_BYTESIZE(format)) * channels;
}

void _destroy(ryo::InternalAudioStream* m_internal) {
    if (!m_internal)
        return;

    if (m_internal->track) {
        MIX_StopTrack(m_internal->track, 0);
        MIX_SetTrackAudioStream(m_internal->track, nullptr);
        MIX_DestroyTrack(m_internal->track);
    }

    if (m_internal->stream)
        SDL_DestroyAudioStream(m_internal->stream);

    delete m_internal;
}

namespace ryo {
    AudioStream::AudioStream(const AudioEngine& engine, AudioStreamDesc streamDesc) {
        SDL_AudioFormat format;
        if (!_validDesc(engine, streamDesc, format))
            return;

        SDL_AudioSpec sourceSpec{};
        sourceSpec.format = format;
        sourceSpec.channels = streamDesc.channels;
        sourceSpec.freq = static_cast<int>(streamDesc.sampleRate);

        SDL_AudioSpec outputSpec{};
        if (!MIX_GetMixerFormat(engine.m_internal->mixer, &outputSpec)) {
            errorSet("Failed to get audio mixer format: %s", SDL_GetError());
            return;
        }

        SDL_AudioStream* stream = SDL_CreateAudioStream(&sourceSpec, &outputSpec);
        if (!stream) {
            errorSet("Failed to create audio stream: %s", SDL_GetError());
            return;
        }

        MIX_Track* track = MIX_CreateTrack(engine.m_internal->mixer);
        if (!track) {
            errorSet("Failed to create track for audio stream: %s", SDL_GetError());
            SDL_DestroyAudioStream(stream);
            return;
        }

        if (!MIX_SetTrackAudioStream(track, stream)) {
            errorSet("Failed to set audio stream on track: %s", SDL_GetError());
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

        m_internal = intern;
    }

    AudioStream::~AudioStream() {
        _destroy(m_internal);
    }

    AudioStream::AudioStream(AudioStream&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    AudioStream& AudioStream::operator=(AudioStream&& other) {
        if (this == &other)
            return *this;

        _destroy(m_internal);
        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool AudioStream::valid() const {
        return m_internal != nullptr && m_internal->stream != nullptr && m_internal->track != nullptr;
    }

    uint32_t AudioStream::write(const void* frames, uint32_t frameCount) {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return 0;
        }

        if (!frames) {
            errorSet("AudioStream.write frames is nullptr");
            return 0;
        }

        if (frameCount == 0)
            return 0;

        const uint32_t bytesPerFrame = _bytesPerFrame(m_internal->format, m_internal->channels);
        const int queuedBytes = SDL_GetAudioStreamQueued(m_internal->stream);

        if (queuedBytes < 0) {
            errorSet("Failed to query audio stream queue: %s", SDL_GetError());
            return 0;
        }

        const uint32_t queuedFrames = static_cast<uint32_t>(queuedBytes) / bytesPerFrame;
        if (queuedFrames >= m_internal->bufferFrames)
            return 0;

        uint32_t framesToWrite = frameCount;
        const uint32_t frameSpace = m_internal->bufferFrames - queuedFrames;
        if (framesToWrite > frameSpace)
            framesToWrite = frameSpace;

        const int byteCount = static_cast<int>(framesToWrite * bytesPerFrame);
        if (!SDL_PutAudioStreamData(m_internal->stream, frames, byteCount)) {
            errorSet("Failed to queue audio stream frames: %s", SDL_GetError());
            return 0;
        }

        return framesToWrite;
    }

    uint32_t AudioStream::availableGet() const {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return 0;
        }

        const int queuedBytes = SDL_GetAudioStreamQueued(m_internal->stream);
        if (queuedBytes < 0) {
            errorSet("Failed to query audio stream queue: %s", SDL_GetError());
            return 0;
        }

        return static_cast<uint32_t>(queuedBytes) / _bytesPerFrame(m_internal->format, m_internal->channels);
    }

    bool AudioStream::play() {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return false;
        }

        if (!MIX_StopTrack(m_internal->track, 0)) {
            errorSet("Failed to stop audio stream: %s", SDL_GetError());
            return false;
        }

        if (!SDL_ClearAudioStream(m_internal->stream)) {
            errorSet("Failed to clear audio stream: %s", SDL_GetError());
            return false;
        }

        if (!MIX_PlayTrack(m_internal->track, 0)) {
            errorSet("Failed to play audio stream: %s", SDL_GetError());
            return false;
        }

        return true;
    }

    bool AudioStream::resume() {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return false;
        }

        if (MIX_TrackPlaying(m_internal->track))
            return true;

        if (!MIX_TrackPaused(m_internal->track))
            return play();

        if (!MIX_ResumeTrack(m_internal->track)) {
            errorSet("Failed to resume audio stream: %s", SDL_GetError());
            return false;
        }

        return true;
    }

    bool AudioStream::pause() {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return false;
        }

        if (!MIX_TrackPlaying(m_internal->track))
            return true;

        if (!MIX_PauseTrack(m_internal->track)) {
            errorSet("Failed to pause audio stream: %s", SDL_GetError());
            return false;
        }

        return true;
    }

    bool AudioStream::stop() {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return false;
        }

        if (!MIX_StopTrack(m_internal->track, 0)) {
            errorSet("Failed to stop audio stream: %s", SDL_GetError());
            return false;
        }

        if (!SDL_ClearAudioStream(m_internal->stream)) {
            errorSet("Failed to clear audio stream: %s", SDL_GetError());
            return false;
        }

        return true;
    }

    void AudioStream::volumeSet(float volume) {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return;
        }

        if (volume < 0.0f) {
            errorSet("Volume value is less than 0.0f");
            return;
        }

        MIX_SetTrackGain(m_internal->track, volume);
    }

    void AudioStream::clear() {
        if (!valid()) {
            errorSet("Invalid audio stream");
            return;
        }

        if (!SDL_ClearAudioStream(m_internal->stream))
            errorSet("Failed to clear audio stream: %s", SDL_GetError());
    }
}

#include "../audio_stream.h"

#include "../audio_device.h"
#include "../private.h"

namespace ryo {
    SDLMixerStreamBackend::SDLMixerStreamBackend(const Ref<IAudioDeviceBackend>& device)
        : IAudioStreamBackend(device) {}

    SDLMixerStreamBackend::~SDLMixerStreamBackend() {
        if (m_valid)
            destroy();
    }

    bool SDLMixerStreamBackend::initialize(const AudioStreamDesc& desc) {
        RYO_ENSURE(m_device && m_device->isValid(), false, "Invalid audio device backend");
        RYO_ENSURE(!m_initialized, false, "Audio stream backend has already been initialized");
        RYO_ENSURE(desc.sampleRate > 0 && desc.sampleRate <= kSDLMixerMaxSampleRate, false, "Audio stream sample rate is out of range");
        RYO_ENSURE(desc.channels > 0 && desc.channels <= 8, false, "Audio stream channel count must be between 1 and 8");
        RYO_ENSURE(desc.bufferFrames > 0 && desc.bufferFrames <= kSDLMixerMaxBufferFrames, false, "Audio stream buffer size is out of range");
        RYO_ENSURE(desc.volume >= 0.0f, false, "Invalid audio stream configuration volume value");

        SDL_AudioFormat format = SDL_AUDIO_S16;
        if (!_sdlToAudioFormat(desc.format, format)) {
            errorSet("Unsupported audio stream format");
            return false;
        }

        SDLMixerDeviceBackend* device = static_cast<SDLMixerDeviceBackend*>(m_device.get());

        SDL_AudioSpec sourceSpec{};
        sourceSpec.format = format;
        sourceSpec.channels = desc.channels;
        sourceSpec.freq = static_cast<int>(desc.sampleRate);

        SDL_AudioSpec outputSpec{};
        if (!MIX_GetMixerFormat(device->getMixer(), &outputSpec)) {
            errorSet("Failed to get audio mixer format: %s", SDL_GetError());
            return false;
        }

        SDL_AudioStream* stream = SDL_CreateAudioStream(&sourceSpec, &outputSpec);
        if (!stream) {
            errorSet("Failed to create audio stream: %s", SDL_GetError());
            return false;
        }

        MIX_Track* track = MIX_CreateTrack(device->getMixer());
        if (!track) {
            errorSet("Failed to create track for audio stream: %s", SDL_GetError());
            SDL_DestroyAudioStream(stream);
            return false;
        }

        if (!MIX_SetTrackAudioStream(track, stream)) {
            errorSet("Failed to set audio stream on track: %s", SDL_GetError());
            MIX_DestroyTrack(track);
            SDL_DestroyAudioStream(stream);
            return false;
        }

        MIX_SetTrackGain(track, desc.volume);

        m_stream = stream;
        m_track = track;
        m_format = format;
        m_channels = desc.channels;
        m_bufferFrames = desc.bufferFrames;
        m_initialized = true;
        m_valid = true;

        return true;
    }

    bool SDLMixerStreamBackend::destroy() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        if (m_track) {
            MIX_StopTrack(m_track, 0);
            MIX_SetTrackAudioStream(m_track, nullptr);
            MIX_DestroyTrack(m_track);
            m_track = nullptr;
        }

        if (m_stream) {
            SDL_DestroyAudioStream(m_stream);
            m_stream = nullptr;
        }

        m_initialized = false;
        m_valid = false;

        return true;
    }

    bool SDLMixerStreamBackend::isValid() const {
        return m_valid;
    }

    Ref<IAudioDeviceBackend> SDLMixerStreamBackend::getAudioDevice() const {
        RYO_ENSURE(isValid(), nullptr, "Invalid audio stream backend");

        return m_device;
    }

    uint32_t SDLMixerStreamBackend::write(const void* frames, const uint32_t frameCount) {
        RYO_ENSURE(isValid(), 0, "Invalid audio stream backend");
        RYO_ENSURE(frames != nullptr, 0, "Invalid frames array");

        if (frameCount == 0)
            return 0;

        const uint32_t bytesPerFrame = _sdlBytesPerFrame(m_format, m_channels);
        const int queuedBytes = SDL_GetAudioStreamQueued(m_stream);
        if (queuedBytes < 0) {
            errorSet("Failed to query audio stream queue: %s", SDL_GetError());
            return 0;
        }

        const uint32_t queuedFrames = static_cast<uint32_t>(queuedBytes) / bytesPerFrame;
        if (queuedFrames >= m_bufferFrames)
            return 0;

        uint32_t framesToWrite = frameCount;
        const uint32_t frameSpace = m_bufferFrames - queuedFrames;
        if (framesToWrite > frameSpace)
            framesToWrite = frameSpace;

        const int byteCount = static_cast<int>(framesToWrite * bytesPerFrame);
        if (!SDL_PutAudioStreamData(m_stream, frames, byteCount)) {
            errorSet("Failed to queue audio stream frames: %s", SDL_GetError());
            return 0;
        }

        return framesToWrite;
    }

    uint32_t SDLMixerStreamBackend::getAvailable() const {
        RYO_ENSURE(isValid(), 0, "Invalid audio stream backend");

        const int queuedBytes = SDL_GetAudioStreamQueued(m_stream);
        if (queuedBytes < 0) {
            errorSet("Failed to query audio stream queue: %s", SDL_GetError());
            return 0;
        }

        return static_cast<uint32_t>(queuedBytes) / _sdlBytesPerFrame(m_format, m_channels);
    }

    bool SDLMixerStreamBackend::play() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        if (!MIX_StopTrack(m_track, 0)) {
            errorSet("Failed to stop audio stream: %s", SDL_GetError());
            return false;
        }

        if (!SDL_ClearAudioStream(m_stream)) {
            errorSet("Failed to clear audio stream: %s", SDL_GetError());
            return false;
        }

        if (!MIX_PlayTrack(m_track, 0)) {
            errorSet("Failed to play audio stream: %s", SDL_GetError());
            return false;
        }

        m_paused = false;

        return true;
    }

    bool SDLMixerStreamBackend::resume() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        if (MIX_TrackPlaying(m_track))
            return true;

        if (!m_paused)
            return play();

        if (!MIX_ResumeTrack(m_track)) {
            errorSet("Failed to resume audio stream: %s", SDL_GetError());
            return false;
        }

        m_paused = false;

        return true;
    }

    bool SDLMixerStreamBackend::pause() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        if (!MIX_TrackPlaying(m_track))
            return true;

        if (!MIX_PauseTrack(m_track)) {
            errorSet("Failed to pause audio stream: %s", SDL_GetError());
            return false;
        }

        m_paused = true;

        return true;
    }

    bool SDLMixerStreamBackend::stop() {
        RYO_ENSURE(isValid(), false, "Invalid audio stream backend");

        if (!MIX_StopTrack(m_track, 0)) {
            errorSet("Failed to stop audio stream: %s", SDL_GetError());
            return false;
        }

        if (!SDL_ClearAudioStream(m_stream)) {
            errorSet("Failed to clear audio stream: %s", SDL_GetError());
            return false;
        }

        m_paused = false;

        return true;
    }

    void SDLMixerStreamBackend::setVolume(const float volume) {
        RYO_ENSURE_VOID(isValid(), "Invalid audio stream backend");
        RYO_ENSURE_VOID(volume >= 0.0f, "Invalid target volume value");

        MIX_SetTrackGain(m_track, volume);
    }

    void SDLMixerStreamBackend::clear() {
        RYO_ENSURE_VOID(isValid(), "Invalid audio stream backend");

        if (!SDL_ClearAudioStream(m_stream))
            errorSet("Failed to clear audio stream: %s", SDL_GetError());
    }
}

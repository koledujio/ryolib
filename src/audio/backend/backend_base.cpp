#include "ryolib/audio/backend/audio_system.h"
#include "ryolib/audio/backend/audio_device.h"
#include "ryolib/audio/backend/audio_stream.h"
#include "ryolib/audio/backend/sound.h"

#include "ryolib/debug/assert.h"

#include <utility>

namespace ryo {
    IAudioDeviceBackend::IAudioDeviceBackend(Ref<IAudioSystemBackend> system)
        : m_system(std::move(system)) {}

    Ref<IAudioStreamBackend> IAudioDeviceBackend::createAudioStream(const AudioStreamDesc& desc) {
        errorSet("Audio stream creation is not supported by this backend");
        return nullptr;
    }

    Ref<ISoundBackend> IAudioDeviceBackend::createSound(const SoundDesc& desc) {
        errorSet("Sound creation is not supported by this backend");
        return nullptr;
    }

    IAudioStreamBackend::IAudioStreamBackend(Ref<IAudioDeviceBackend> device)
        : m_device(std::move(device)) {}

    ISoundBackend::ISoundBackend(Ref<IAudioDeviceBackend> device)
        : m_device(std::move(device)) {}

    Ref<IAudioDeviceBackend> ISoundBackend::getAudioDevice() const {
        return m_device;
    }

    Ref<ISoundBackend> ISoundBackend::clone() {
        errorSet("Sound cloning is not supported by this backend");
        return nullptr;
    }

    bool ISoundBackend::play() {
        errorSet("Sound playback is not supported by this backend");
        return false;
    }

    bool ISoundBackend::resume() {
        errorSet("Sound playback is not supported by this backend");
        return false;
    }

    bool ISoundBackend::pause() {
        errorSet("Sound playback is not supported by this backend");
        return false;
    }

    bool ISoundBackend::stop() {
        errorSet("Sound playback is not supported by this backend");
        return false;
    }

    void ISoundBackend::setVolume(float volume) {
        errorSet("Sound volume is not supported by this backend");
    }

    void ISoundBackend::setLooping(bool looping) {
        errorSet("Sound looping is not supported by this backend");
    }

    uint32_t ISoundBackend::getDurationMilliseconds() const {
        return 0;
    }

    float ISoundBackend::getDurationSeconds() const {
        return 0.0f;
    }

    uint32_t ISoundBackend::getCurrentMilliseconds() const {
        return 0;
    }

    float ISoundBackend::getCurrentSeconds() const {
        return 0.0f;
    }
}

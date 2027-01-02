#pragma once

#include "../../runtime/object.h"
#include "../../runtime/ref.h"
#include "../../runtime/validatable.h"

#include "../types/sound_desc.h"

namespace ryo {
    class IAudioDeviceBackend;

    /**
     * @brief Backend interface for @ref Sound.
     *
     * Created ready to use by @ref IAudioDeviceBackend::createSound().
     * See @ref Sound for what the API does. The methods below @ref destroy() have
     * default implementations that call @ref errorSet() for unsupported operations,
     * so override only what the backend supports.
     *
     * @see Sound
     * @see errorSet()
     */
    class ISoundBackend : public Object, public IValidatable {
    public:
        /// Stores the device backend this sound belongs to.
        explicit ISoundBackend(Ref<IAudioDeviceBackend> device);

        /// Shuts down the sound. Called once by @ref Sound.
        virtual bool destroy() = 0;

        /// @see Sound::getAudioDevice()
        virtual Ref<IAudioDeviceBackend> getAudioDevice() const;

        /// @see Sound::clone()
        virtual Ref<ISoundBackend> clone();

        /// @see Sound::play()
        virtual bool play();

        /// @see Sound::resume()
        virtual bool resume();

        /// @see Sound::pause()
        virtual bool pause();

        /// @see Sound::stop()
        virtual bool stop();

        /// @see Sound::setVolume()
        virtual void setVolume(float volume);

        /// @see Sound::setLooping()
        virtual void setLooping(bool looping);

        /// @see Sound::getDurationMilliseconds()
        virtual uint32_t getDurationMilliseconds() const;

        /// @see Sound::getDurationSeconds()
        virtual float getDurationSeconds() const;

        /// @see Sound::getCurrentMilliseconds()
        virtual uint32_t getCurrentMilliseconds() const;

        /// @see Sound::getCurrentSeconds()
        virtual float getCurrentSeconds() const;

    protected:
        Ref<IAudioDeviceBackend> m_device;
    };
}

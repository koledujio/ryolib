#include "ryolib/audio.h"

namespace ryo {
    struct InternalSound {};

    Sound::Sound(const AudioEngine& engine, SoundDesc soundDesc) {}
    Sound::Sound(const AudioEngine& engine, const Sound& source) {}
    Sound::~Sound() {}

    Sound::Sound(Sound&&) {}
    Sound& Sound::operator=(Sound&&) {return *this;}

    bool Sound::valid() const {return true;}

    bool Sound::play() {return true;}
    bool Sound::resume() {return true;}
    bool Sound::pause() {return true;}
    bool Sound::stop() {return true;}

    void Sound::volumeSet(float volume) {}
    void Sound::loopingSet(bool looping) {}

    uint32_t Sound::durationMilisecondsGet() const {return 0;}
    float Sound::durationSecondsGet() const {return 0.0f;}
    uint32_t Sound::currentMilisecondsGet() const {return 0;}
    float Sound::currentSecondsGet() const {return 0.0f;}
}
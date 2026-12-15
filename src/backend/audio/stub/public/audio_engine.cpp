#include "ryolib/audio.h"

namespace ryo {
    struct InternalAudioEngine {};

    AudioEngine::AudioEngine() {}
    AudioEngine::~AudioEngine() {}

    AudioEngine::AudioEngine(AudioEngine&&) {}
    AudioEngine& AudioEngine::operator=(AudioEngine&&) {return *this;}

    bool AudioEngine::valid() const {return true;}

    bool AudioEngine::masterVolumeSet(float volume) {return true;}
}
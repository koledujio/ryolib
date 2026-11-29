#include "ryolib/audio.h"

namespace ryo {
    struct InternalAudioStream {};

    AudioStream::AudioStream(const AudioEngine& engine, AudioStreamDesc streamDesc) {}
    AudioStream::~AudioStream() {}

    AudioStream::AudioStream(AudioStream&&) {}
    AudioStream& AudioStream::operator=(AudioStream&&) {return *this;}

    bool AudioStream::valid() const {return true;}

    uint32_t AudioStream::write(const void* frames, uint32_t frameCount) {return frameCount;}
    uint32_t AudioStream::available_get() const {return 0;}

    bool AudioStream::play() {return true;}
    bool AudioStream::resume() {return true;}
    bool AudioStream::pause() {return true;}
    bool AudioStream::stop() {return true;}

    void AudioStream::volume_set(float volume) {}
    void AudioStream::clear() {}
}

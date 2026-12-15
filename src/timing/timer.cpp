#include "private.h"

#include "ryolib/timing/timer.h"

#include <chrono>
#include <cmath>

namespace ryo {
    namespace {
        long long ticksNow() {
            using clock = std::chrono::steady_clock;
            return std::chrono::duration_cast<std::chrono::nanoseconds>(
                clock::now().time_since_epoch()
            ).count();
        }
    }

    Timer::Timer(double stepsPerSecond, float maxDelta) {
        if (!std::isfinite(maxDelta) || maxDelta <= 0.0f) {
            errorSet("Invalid timer max delta");
        } else {
            m_maxDelta = maxDelta;
        }

        stepRateSet(stepsPerSecond);
    }

    bool Timer::stepRateSet(double stepsPerSecond) {
        if (!std::isfinite(stepsPerSecond) || stepsPerSecond <= 0.0) {
            errorSet("Invalid timer step rate");
            return false;
        }

        m_stepRate = stepsPerSecond;
        accumulator = 0.0;
        return true;
    }

    double Timer::stepRateGet() const {
        return m_stepRate;
    }

    bool Timer::maxDeltaSet(float seconds) {
        if (!std::isfinite(seconds) || seconds <= 0.0f) {
            errorSet("Invalid timer max delta");
            return false;
        }

        m_maxDelta = seconds;
        if (m_delta > m_maxDelta)
            m_delta = m_maxDelta;
        return true;
    }

    float Timer::maxDeltaGet() const {
        return m_maxDelta;
    }

    void Timer::reset() {
        m_lastTicks = 0;
        m_started = false;
        accumulator = 0.0;
        m_elapsed = 0.0;
        m_delta = 0.0f;
    }

    float Timer::tick() {
        const long long now = ticksNow();
        float delta = 0.0f;

        if (m_started && now >= m_lastTicks) {
            const double seconds = static_cast<double>(now - m_lastTicks) / 1000000000.0;
            if (std::isfinite(seconds)) {
                delta = static_cast<float>(seconds);
                if (delta > m_maxDelta)
                    delta = m_maxDelta;
                if (delta < 0.0f)
                    delta = 0.0f;
            }
        }

        m_lastTicks = now;
        m_started = true;
        m_delta = delta;
        m_elapsed += static_cast<double>(delta);
        accumulator += static_cast<double>(delta);
        return delta;
    }

    float Timer::deltaGet() const {
        return m_delta;
    }

    double Timer::elapsedGet() const {
        return m_elapsed;
    }

    unsigned int Timer::stepsTake() {
        if (m_stepRate <= 0.0 || !std::isfinite(m_stepRate))
            return 0;

        const double step = 1.0 / m_stepRate;
        unsigned int steps = 0;
        while (accumulator >= step) {
            accumulator -= step;
            ++steps;
        }
        return steps;
    }

    float Timer::interpolationGet() const {
        if (m_stepRate <= 0.0 || !std::isfinite(m_stepRate))
            return 0.0f;

        float fraction = static_cast<float>(accumulator * m_stepRate);
        if (fraction < 0.0f)
            return 0.0f;
        if (fraction > 1.0f)
            return 1.0f;
        return fraction;
    }
}

#include "private.h"

#include "ryolib/timing/timer.h"

#include <chrono>
#include <cmath>

namespace ryo {
    namespace {
        long long ticks_now() {
            using clock = std::chrono::steady_clock;
            return std::chrono::duration_cast<std::chrono::nanoseconds>(
                clock::now().time_since_epoch()
            ).count();
        }
    }

    Timer::Timer(double stepsPerSecond, float maxDelta) {
        if (!std::isfinite(maxDelta) || maxDelta <= 0.0f) {
            error_set("Invalid timer max delta");
        } else {
            m_maxDelta = maxDelta;
        }

        step_rate_set(stepsPerSecond);
    }

    bool Timer::step_rate_set(double stepsPerSecond) {
        if (!std::isfinite(stepsPerSecond) || stepsPerSecond <= 0.0) {
            error_set("Invalid timer step rate");
            return false;
        }

        m_stepRate = stepsPerSecond;
        m_accumulator = 0.0;
        return true;
    }

    double Timer::step_rate_get() const {
        return m_stepRate;
    }

    bool Timer::max_delta_set(float seconds) {
        if (!std::isfinite(seconds) || seconds <= 0.0f) {
            error_set("Invalid timer max delta");
            return false;
        }

        m_maxDelta = seconds;
        if (m_delta > m_maxDelta)
            m_delta = m_maxDelta;
        return true;
    }

    float Timer::max_delta_get() const {
        return m_maxDelta;
    }

    void Timer::reset() {
        m_lastTicks = 0;
        m_started = false;
        m_accumulator = 0.0;
        m_elapsed = 0.0;
        m_delta = 0.0f;
    }

    float Timer::tick() {
        const long long now = ticks_now();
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
        m_accumulator += static_cast<double>(delta);
        return delta;
    }

    float Timer::delta_get() const {
        return m_delta;
    }

    double Timer::elapsed_get() const {
        return m_elapsed;
    }

    unsigned int Timer::steps_take() {
        if (m_stepRate <= 0.0 || !std::isfinite(m_stepRate))
            return 0;

        const double step = 1.0 / m_stepRate;
        unsigned int steps = 0;
        while (m_accumulator >= step) {
            m_accumulator -= step;
            ++steps;
        }
        return steps;
    }

    float Timer::interpolation_get() const {
        if (m_stepRate <= 0.0 || !std::isfinite(m_stepRate))
            return 0.0f;

        float fraction = static_cast<float>(m_accumulator * m_stepRate);
        if (fraction < 0.0f)
            return 0.0f;
        if (fraction > 1.0f)
            return 1.0f;
        return fraction;
    }
}

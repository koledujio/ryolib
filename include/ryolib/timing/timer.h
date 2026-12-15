#pragma once

namespace ryo {
    /// Default upper limit for one measured frame delta, in seconds.
    constexpr float TIMER_DEFAULT_MAX_DELTA = 0.25f;

    /**
     * @brief Monotonic clock with a fixed-step accumulator.
     * 
     * TODO: change this to a struct and add C bindings
     *
     * tick() is the library's frame delta source. Call it once per frame, then
     * advance the simulation once for every step returned by stepsTake().
     * interpolationGet() returns the leftover fraction of a step.
     *
     * The step rate is supplied explicitly by the caller.
     */
    class Timer {
    public:
        /**
         * @brief Creates a timer with an explicit step rate.
         *
         * @param[in] stepsPerSecond Number of fixed steps per second. Must be positive
         *              and finite. An invalid rate sets an error and leaves the timer
         *              able to measure deltas, but stepsTake() returns 0.
         * @param[in] maxDelta Largest accepted delta in seconds. Values that are not
         *              positive and finite are replaced with @ref TIMER_DEFAULT_MAX_DELTA
         *              and set an error.
         */
        explicit Timer(double stepsPerSecond, float maxDelta = TIMER_DEFAULT_MAX_DELTA);

        /**
         * @brief Changes the step rate and clears pending steps.
         *
         * @return False on an invalid rate, with an error retrievable via errorGet().
         */
        bool stepRateSet(double stepsPerSecond);

        /// Gets the fixed-step rate in steps per second.
        double stepRateGet() const;

        /**
         * @brief Sets the largest delta accepted by tick(), in seconds.
         *
         * @return False on an invalid value, with an error retrievable via errorGet().
         */
        bool maxDeltaSet(float seconds);

        /// Gets the largest delta accepted by tick(), in seconds.
        float maxDeltaGet() const;

        /// Restarts the clock and clears elapsed time, accumulated steps and delta.
        void reset();

        /**
         * @brief Measures the elapsed time in seconds and adds it to the accumulator.
         *
         * The first call returns 0.0f. Deltas larger than maxDeltaGet() are clamped,
         * so a long stall cannot fast-forward the simulation.
         */
        float tick();

        /// Gets the last delta returned by tick(), in seconds.
        float deltaGet() const;

        /// Gets the total clamped time measured since construction or reset().
        double elapsedGet() const;

        /**
         * @brief Takes and clears the pending whole steps.
         *
         * @return Number of steps available. Each step lasts 1 / stepRateGet() seconds.
         */
        unsigned int stepsTake();

        /**
         * @brief Gets the leftover fraction of a step after the last stepsTake().
         *
         * @return A value in [0, 1], or 0.0f when no valid step rate is set.
         */
        float interpolationGet() const;

    private:
        long long m_lastTicks = 0;
        double accumulator = 0.0;
        double m_elapsed = 0.0;
        double m_stepRate = 0.0;
        float m_maxDelta = TIMER_DEFAULT_MAX_DELTA;
        float m_delta = 0.0f;
        bool m_started = false;
    };
}
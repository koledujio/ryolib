#include "private.h"

#include <ryolib/timing.h>
#include <ryolibc/timing.h>

#include <cmath>

ryo::Timer& to_cpp(RyoTimer* timer) {
    return *reinterpret_cast<ryo::Timer*>(timer);
}

const ryo::Timer& to_cpp(const RyoTimer* timer) {
    return *reinterpret_cast<const ryo::Timer*>(timer);
}

extern "C" {
    RyoTimer* ryo_timer_create(double stepsPerSecond) {
        RYO_C_REQUIRE(std::isfinite(stepsPerSecond) && stepsPerSecond > 0.0, nullptr)

        RYO_C_TRY
        return reinterpret_cast<RyoTimer*>(new ryo::Timer(stepsPerSecond));
        RYO_C_CATCH(nullptr)
    }

    void ryo_timer_destroy(RyoTimer* timer) {
        RYO_C_REQUIRE_VOID(timer);
        delete reinterpret_cast<ryo::Timer*>(timer);
    }

    RYBOOL ryo_timer_step_rate_set(RyoTimer* timer, double stepsPerSecond) {
        RYO_C_REQUIRE(timer, RYFALSE);
        RYO_C_REQUIRE(std::isfinite(stepsPerSecond) && stepsPerSecond > 0.0, RYFALSE);
        return to_cpp(timer).step_rate_set(stepsPerSecond) ? RYTRUE : RYFALSE;
    }

    double ryo_timer_step_rate_get(const RyoTimer* timer) {
        RYO_C_REQUIRE(timer, 0.0);
        return to_cpp(timer).step_rate_get();
    }

    RYBOOL ryo_timer_max_delta_set(RyoTimer* timer, float seconds) {
        RYO_C_REQUIRE(timer, RYFALSE);
        RYO_C_REQUIRE(std::isfinite(seconds) && seconds > 0.0f, RYFALSE);
        return to_cpp(timer).max_delta_set(seconds) ? RYTRUE : RYFALSE;
    }

    float ryo_timer_max_delta_get(const RyoTimer* timer) {
        RYO_C_REQUIRE(timer, 0.0f);
        return to_cpp(timer).max_delta_get();
    }

    void ryo_timer_reset(RyoTimer* timer) {
        RYO_C_REQUIRE_VOID(timer);
        to_cpp(timer).reset();
    }

    float ryo_timer_tick(RyoTimer* timer) {
        RYO_C_REQUIRE(timer, 0.0f);
        return to_cpp(timer).tick();
    }

    float ryo_timer_delta_get(const RyoTimer* timer) {
        RYO_C_REQUIRE(timer, 0.0f);
        return to_cpp(timer).delta_get();
    }

    double ryo_timer_elapsed_get(const RyoTimer* timer) {
        RYO_C_REQUIRE(timer, 0.0);
        return to_cpp(timer).elapsed_get();
    }

    unsigned int ryo_timer_steps_take(RyoTimer* timer) {
        RYO_C_REQUIRE(timer, 0);
        return to_cpp(timer).steps_take();
    }

    float ryo_timer_interpolation_get(const RyoTimer* timer) {
        RYO_C_REQUIRE(timer, 0.0f);
        return to_cpp(timer).interpolation_get();
    }
}

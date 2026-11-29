#ifndef RYOLIBC_TIMING_H
#define RYOLIBC_TIMING_H

#include "exports.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct RyoTimer RyoTimer;

RYOLIBC_API RyoTimer* ryo_timer_create(double stepsPerSecond);
RYOLIBC_API void ryo_timer_destroy(RyoTimer* timer);

RYOLIBC_API RYBOOL ryo_timer_step_rate_set(RyoTimer* timer, double stepsPerSecond);
RYOLIBC_API double ryo_timer_step_rate_get(const RyoTimer* timer);

RYOLIBC_API RYBOOL ryo_timer_max_delta_set(RyoTimer* timer, float seconds);
RYOLIBC_API float ryo_timer_max_delta_get(const RyoTimer* timer);

RYOLIBC_API void ryo_timer_reset(RyoTimer* timer);

RYOLIBC_API float ryo_timer_tick(RyoTimer* timer);
RYOLIBC_API float ryo_timer_delta_get(const RyoTimer* timer);
RYOLIBC_API double ryo_timer_elapsed_get(const RyoTimer* timer);

RYOLIBC_API unsigned int ryo_timer_steps_take(RyoTimer* timer);

RYOLIBC_API float ryo_timer_interpolation_get(const RyoTimer* timer);

#ifdef __cplusplus
}
#endif

#endif // RYOLIBC_TIMING_H

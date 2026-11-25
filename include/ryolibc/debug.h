#ifndef RYOLIBC_DEBUG_H
#define RYOLIBC_DEBUG_H

#include "exports.h"

#ifdef __cplusplus
extern "C" {
#endif

RYOLIBC_API void ryo_error_set(const char* format, ...);
RYOLIBC_API const char* ryo_error_get(void);
RYOLIBC_API void ryo_error_clear(void);

#ifdef __cplusplus
}
#endif

#endif // RYOLIBC_DEBUG_H
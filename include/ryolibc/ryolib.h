#ifndef RYOLIBC_RYOLIB_H
#define RYOLIBC_RYOLIB_H

#include "exports.h"

#ifdef __cplusplus
extern "C" {
#endif

#define RYOLIBC_ABI_VERSION_MAJOR 0
#define RYOLIBC_ABI_VERSION_MINOR 3

RYOLIBC_API int ryo_abi_version_get_major(void);
RYOLIBC_API int ryo_abi_version_get_minor(void);
RYOLIBC_API const char* ryo_abi_version_get_string(void);

#ifdef __cplusplus
}
#endif

#include "audio.h"
#include "debug.h"
#include "graphics.h"
#include "image.h"
#include "math.h"
#include "text.h"
#include "windowing.h"
#include "timing.h"

#endif // RYOLIBC_RYOLIB_H

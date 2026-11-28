#include "private.h"

#include <ryolibc/ryolib.h>

#define RYOLIBC_STRINGIFY_IMPL(value) #value
#define RYOLIBC_STRINGIFY(value) RYOLIBC_STRINGIFY_IMPL(value)

extern "C" {
    int ryo_abi_version_get_major(void) {
        return RYOLIBC_ABI_VERSION_MAJOR;
    }

    int ryo_abi_version_get_minor(void) {
        return RYOLIBC_ABI_VERSION_MINOR;
    }

    const char* ryo_abi_version_get_string(void) {
        return RYOLIBC_STRINGIFY(RYOLIBC_ABI_VERSION_MAJOR) "."
             RYOLIBC_STRINGIFY(RYOLIBC_ABI_VERSION_MINOR);
    }
}

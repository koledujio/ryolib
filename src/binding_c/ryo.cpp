#include "private.h"

#include <ryolibc/ryolib.h>

extern "C" {
    int ryo_abi_version_get_major(void) {
        return RYOLIBC_ABI_VERSION_MAJOR;
    }

    int ryo_abi_version_get_minor(void) {
        return RYOLIBC_ABI_VERSION_MINOR;
    }

    const char* ryo_abi_version_get_string(void) {
        return "0.1";
    }
}

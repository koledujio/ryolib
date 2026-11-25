#include "private.h"

#include <ryolibc/debug.h>

#include <cstdarg>
#include <cstdio>

extern "C" {
    void ryo_error_set(const char* format, ...) {
        char message[1024];

        va_list args;
        va_start(args, format);
        vsnprintf(message, sizeof(message), format, args);
        va_end(args);

        RYO_C_TRY
        ryo::error_set("%s", message);
        RYO_C_CATCH_VOID
    }

    const char* ryo_error_get(void) {
        return ryo::error_get();
    }

    void ryo_error_clear(void) {
        RYO_C_TRY
        ryo::error_clear();
        RYO_C_CATCH_VOID
    }
}

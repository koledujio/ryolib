#ifndef RYOLIBC_TEXT_H
#define RYOLIBC_TEXT_H

#include <stddef.h>
#include <stdint.h>

#include "exports.h"
#include "graphics.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct RyoFont RyoFont;

typedef struct RyoFontConfig {
    const char* path;

    const void* memory;
    size_t memorySize;

    float fontSize;
} RyoFontConfig;

RYOLIBC_API RyoFont* ryo_font_create(RyoFontConfig config);
RYOLIBC_API void ryo_font_destroy(RyoFont* font);
RYOLIBC_API RYBOOL ryo_font_valid(RyoFont* font);
RYOLIBC_API RYBOOL ryo_font_fallback_add(RyoFont* font, RyoFont* fallback);
RYOLIBC_API void ryo_font_fallback_remove(RyoFont* font, RyoFont* fallback);
RYOLIBC_API void ryo_font_fallback_clear(RyoFont* font);
RYOLIBC_API RYBOOL ryo_font_pixels_render_line(RyoFont* font, const char* text, RyoColor color, int* outWidth, int* outHeight, void** outPixels);
RYOLIBC_API void ryo_font_pixels_free(RyoFont* font, void* pixels);

#ifdef __cplusplus
}
#endif

#endif // RYOLIBC_TEXT_H
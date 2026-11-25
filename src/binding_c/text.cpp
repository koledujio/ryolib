#include "private.h"

#include <ryolib/text.h>
#include <ryolibc/text.h>

namespace {
    ryo::FontConfig to_cpp(RyoFontConfig config) {
        ryo::FontConfig result{};
        result.path = config.path;
        result.memory = config.memory;
        result.memorySize = config.memorySize;
        result.fontSize = config.fontSize;
        return result;
    }

    ryo::Color to_cpp(RyoColor color) {
        return ryo::Color{color.r, color.g, color.b, color.a};
    }
}

extern "C" {
    RyoFont* ryo_font_create(RyoFontConfig config) {
        RYO_C_TRY
        return reinterpret_cast<RyoFont*>(new ryo::Font(to_cpp(config)));
        RYO_C_CATCH(nullptr)
    }

    void ryo_font_destroy(RyoFont* font) {
        RYO_C_TRY
        delete reinterpret_cast<ryo::Font*>(font);
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_font_valid(RyoFont* font) {
        if (!font)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Font*>(font)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_font_fallback_add(RyoFont* font, RyoFont* fallback) {
        if (!font || !fallback)
            return RYFALSE;

        RYO_C_TRY
        const ryo::Font& cppFallback = *reinterpret_cast<const ryo::Font*>(fallback);
        return reinterpret_cast<ryo::Font*>(font)->fallback_add(cppFallback) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    void ryo_font_fallback_remove(RyoFont* font, RyoFont* fallback) {
        if (!font || !fallback)
            return;

        RYO_C_TRY
        const ryo::Font& cppFallback = *reinterpret_cast<const ryo::Font*>(fallback);
        reinterpret_cast<ryo::Font*>(font)->fallback_remove(cppFallback);
        RYO_C_CATCH_VOID
    }

    void ryo_font_fallback_clear(RyoFont* font) {
        if (!font)
            return;

        RYO_C_TRY
        reinterpret_cast<ryo::Font*>(font)->fallback_clear();
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_font_pixels_render_line(RyoFont* font, const char* text, RyoColor color, int* outWidth, int* outHeight, void** outPixels) {
        if (!font || !outWidth || !outHeight || !outPixels)
            return RYFALSE;

        RYO_C_TRY
        int width = 0;
        int height = 0;
        void* pixels = nullptr;
        const ryo::Font& cppFont = *reinterpret_cast<const ryo::Font*>(font);

        if (!cppFont.pixels_render_line(text, to_cpp(color), width, height, pixels))
            return RYFALSE;

        *outWidth = width;
        *outHeight = height;
        *outPixels = pixels;
        return RYTRUE;
        RYO_C_CATCH(RYFALSE)
    }

    void ryo_font_pixels_free(RyoFont* font, void* pixels) {
        if (!font)
            return;

        RYO_C_TRY
        reinterpret_cast<const ryo::Font*>(font)->pixels_free(pixels);
        RYO_C_CATCH_VOID
    }
}

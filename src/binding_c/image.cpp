#include "private.h"

#include <ryolib/image.h>
#include <ryolibc/image.h>

extern "C" {
    RYBOOL ryo_image_load(const char* path, int* outWidth, int* outHeight, void** outPixels) {
        if (!outWidth || !outHeight || !outPixels)
            return RYFALSE;

        RYO_C_TRY
        int width = 0;
        int height = 0;
        void* pixels = nullptr;

        if (!ryo::image_load(path, width, height, pixels))
            return RYFALSE;

        *outWidth = width;
        *outHeight = height;
        *outPixels = pixels;
        return RYTRUE;
        RYO_C_CATCH(RYFALSE)
    }

    void ryo_image_free_pixels(void* pixels) {
        RYO_C_TRY
        ryo::image_free_pixels(pixels);
        RYO_C_CATCH_VOID
    }

    RyoTexture* ryo_image_load_texture(RyoRenderer* renderer, const char* path, int* outWidth, int* outHeight) {
        if (!renderer)
            return nullptr;

        RYO_C_TRY
        int width = 0;
        int height = 0;
        const ryo::Renderer& cppRenderer = *reinterpret_cast<const ryo::Renderer*>(renderer);
        ryo::Texture* texture = ryo::image_load_texture(cppRenderer, path, width, height);

        if (outWidth)
            *outWidth = width;
        if (outHeight)
            *outHeight = height;

        return reinterpret_cast<RyoTexture*>(texture);
        RYO_C_CATCH(nullptr)
    }
}

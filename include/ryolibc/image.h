#ifndef RYOLIBC_IMAGE_H
#define RYOLIBC_IMAGE_H

#include "exports.h"
#include "graphics.h"

#ifdef __cplusplus
extern "C" {
#endif

RYOLIBC_API RYBOOL ryo_image_load(const char* path, int* outWidth, int* outHeight, void** outPixels);
RYOLIBC_API void ryo_image_free_pixels(void* pixels);
RYOLIBC_API RyoTexture* ryo_image_load_texture(RyoRenderer* renderer, const char* path, int* outWidth, int* outHeight);

#ifdef __cplusplus
}
#endif

#endif // RYOLIBC_IMAGE_H

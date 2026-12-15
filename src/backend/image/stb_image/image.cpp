#include "private.h"

namespace ryo {
    bool imageLoad(const char* path, int& outWidth, int& outHeight, void*& outPixels) {
        RYO_ENSURE(path, false, "Null path pointer provided");

        int channels;
        unsigned char* pixels = stbi_load(path, &outWidth, &outHeight, &channels, 4);
        if (!pixels) {
            errorSet("Failed to load image '%s': %s", path, stbi_failure_reason());
            outPixels = nullptr;
            return false;
        }

        outPixels = pixels;
        return true;
    }

    void imageFreePixels(void* pixels) {
        RYO_ENSURE_VOID(pixels, "Null pixels pointer provided");

        stbi_image_free(pixels);
    }

    Texture* imageLoadTexture(const Renderer& renderer, const char* path, int& outWidth, int& outHeight) {
        int width, height;
        void* pixels;

        if (!imageLoad(path, width, height, pixels)) {
            return nullptr; // image load prints error already, it has more data about the error
        }

        TextureDesc desc{static_cast<unsigned int>(width), static_cast<unsigned int>(height), TEXTURE_PIXEL_FORMAT_RGBA8_UNORM, pixels};
        Texture* texture = new Texture(renderer, desc);
        if (!texture->valid()) {
            delete texture;
            errorSet("Failed to create texture from image '%s': %s", path, errorGet());
            imageFreePixels(pixels);
            return nullptr;
        }

        imageFreePixels(pixels);

        outWidth = width;
        outHeight = height;

        return texture;
    }
}
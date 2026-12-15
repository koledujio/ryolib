#pragma once

#include "../graphics/texture.h"

namespace ryo {
    /**
     * @brief Loads and decodes an image from a path into a pixel buffer.
     *
     * @pre The path must not be nullptr.
     *
     * @note The pixel buffer allocated by this function must be freed using @ref imageFreePixels().
     * @note On failure, an error message is set and can be retrieved via @ref errorGet().
     *
     * @param[in]  path      Path of the image to decode
     * @param[out] outWidth  Width of the pixel buffer
     * @param[out] outHeight Height of the pixel buffer
     * @param[out] outPixels Pointer to the pixel buffer
     *
     * @return True if succeeded, false if failed.
     */
    bool imageLoad(const char* path, int& outWidth, int& outHeight, void*& outPixels);

    /**
     * @brief Frees an allocated image pixel buffer.
     *
     * @pre The pixel buffer pointer must not be nullptr and must have been allocated by @ref imageLoad().
     *
     * @param[in] pixels Pointer to the pixel buffer to be freed.
     */
    void imageFreePixels(void* pixels);

    /**
     * @brief Loads, decodes and uploads an image from a specified path to a texture.
     *
     * @pre The path must not be nullptr.
     *
     * @note On failure, an error message is set and can be retrieved via @ref errorGet().
     *
     * @param[in]  renderer  Renderer to use for texture creation.
     * @param[in]  path      Path to the image to decode and upload.
     * @param[out] outWidth  Width of the texture.
     * @param[out] outHeight Height of the texture.
     *
     * @return Pointer to a valid texture on success, otherwise nullptr or invalid texture if failed.
     */
    Texture* imageLoadTexture(const Renderer& renderer, const char* path, int& outWidth, int& outHeight);
}
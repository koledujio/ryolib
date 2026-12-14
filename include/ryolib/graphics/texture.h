#pragma once

#include "basic_types.h"

namespace ryo {
    // Forward declarations
    struct Renderer;

    /**
     * @brief Backend-specific internal implementation struct.
     */
    struct InternalTexture;

    /**
     * @brief Description of a texture to create.
     *
     * @see Texture
     * @see TexturePixelFormat
     */
    struct TextureDesc {
        /// Width of the texture in pixels.
        unsigned int width = 0;

        /// Height of the texture in pixels.
        unsigned int height = 0;

        /// Layout of the pixel data.
        TexturePixelFormat format = TEXTURE_PIXEL_FORMAT_RGBA8_UNORM;

        /**
         * @brief Initial pixel data, or null for an updatable texture without initial contents.
         *
         * Must not be null unless @ref updatable is true.
         */
        const void* initialPixels = nullptr;

        /**
         * @brief Distance in bytes between the start of consecutive rows in @ref initialPixels.
         *
         * Set to 0 for tightly packed rows. When set explicitly it must be at least
         * @ref width * 4 and a multiple of 4.
         */
        unsigned int bytesPerRow = 0;

        /**
         * @brief Whether the texture can be modified after creation with @ref Texture::update().
         *
         * Updatable textures can be created without @ref initialPixels, in which case their
         * contents are undefined until the first update.
         */
        bool updatable = false;
    };

    /**
     * @brief A 2D image the graphics subsystem can sample from.
     *
     * Textures are created with pixel data and used as the source in a @ref DrawCall,
     * or obtained from a @ref RenderTarget. Textures created with
     * @ref TextureDesc::updatable set to true can be refreshed with @ref update()
     * without recreating the graphics resource.
     */
    struct Texture {
        InternalTexture* internal = nullptr;

        /**
         * @brief Creates a texture from a description and uploads its initial pixels.
         *
         * @param[in] renderer Renderer to create the texture with.
         * @param[in] desc     Size, format and upload options for the texture.
         *
         * @pre The @p renderer must be valid (@ref Renderer::valid() == true).
         * @pre @ref TextureDesc::width and @ref TextureDesc::height must be greater than 0.
         * @pre @ref TextureDesc::initialPixels must not be null unless
         *      @ref TextureDesc::updatable is true.
         * @pre No frame has to be in progress on the @p renderer.
         *
         * @note Initial pixel data is uploaded right away and doesn't have to be kept around.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see Renderer
         * @see TextureDesc
         * @see update()
         * @see valid()
         * @see error_get()
         */
        Texture(const Renderer& renderer, TextureDesc desc);

        /**
         * @brief Creates a texture that takes over an already existing internal texture.
         *
         * Used internally to expose a render target's textures, refer to
         * @ref RenderTarget::texture_color_get().
         *
         * @param[in] internal Internal texture to take over.
         *
         * @see RenderTarget
         */
        Texture(InternalTexture* internal);
        ~Texture();

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        Texture(Texture&&);
        Texture& operator=(Texture&&);

        /**
         * @brief Checks if the texture is valid and initialized.
         *
         * @return True if the texture is initialized, false otherwise.
         *
         * @see error_get()
         */
        bool valid() const;

        /**
         * @brief Replaces the contents of an updatable texture.
         *
         * @param[in] pixels       Pixel data in the texture's @ref TextureDesc::format.
         * @param[in] bytesPerRow  Distance in bytes between consecutive rows in @p pixels,
         *                         or 0 for tightly packed rows.
         *
         * @return True if the upload succeeded, false otherwise.
         *
         * @pre The texture must be valid and created with @ref TextureDesc::updatable set to true.
         * @pre @p pixels must not be null, and @p bytesPerRow must be at least the texture
         *      width in bytes and a multiple of 4 when set explicitly.
         * @pre The texture must not be currently sampled by an active draw pass.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see TextureDesc::updatable
         * @see update_region()
         * @see error_get()
         */
        bool update(const void* pixels, unsigned int bytesPerRow = 0);

        /**
         * @brief Replaces a rectangular region of an updatable texture.
         *
         * Backends that cannot partially update a texture may upload the whole texture.
         *
         * @param[in] x            Left edge of the region in pixels.
         * @param[in] y            Top edge of the region in pixels.
         * @param[in] width        Width of the region in pixels.
         * @param[in] height       Height of the region in pixels.
         * @param[in] pixels       Pixel data in the texture's @ref TextureDesc::format.
         * @param[in] bytesPerRow  Distance in bytes between consecutive rows in @p pixels,
         *                         or 0 for tightly packed rows.
         *
         * @return True if the upload succeeded, false otherwise.
         *
         * @pre The texture must be valid and created with @ref TextureDesc::updatable set to true.
         * @pre The region must lie within the texture bounds, and @p pixels must not be null.
         * @pre The texture must not be currently sampled by an active draw pass.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see update()
         * @see error_get()
         */
        bool update_region(unsigned int x, unsigned int y, unsigned int width, unsigned int height, const void* pixels, unsigned int bytesPerRow = 0);
    };
}

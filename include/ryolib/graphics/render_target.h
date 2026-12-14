#pragma once

namespace ryo {
    // Forward declarations
    struct Renderer;
    struct Texture;

    /**
     * @brief Backend-specific internal implementation struct.
     */
    struct InternalRenderTarget;

    /**
     * @brief Offscreen render target.
     *
     * A color texture with a depth and stencil texture attached to it, which can be rendered
     * into with @ref Renderer::draw_pass_begin() and sampled from afterwards. Useful for
     * rendering into a texture instead of the window, refer to @ref Texture.
     *
     * @see Renderer
     * @see Renderer::draw_pass_begin()
     */
    struct RenderTarget {
        InternalRenderTarget* internal = nullptr;

        /**
         * @brief Creates a render target with the given dimensions.
         *
         * @param[in] renderer Renderer to create the render target's textures with.
         * @param[in] width    Width of the render target in pixels.
         * @param[in] height   Height of the render target in pixels.
         *
         * @pre The @p renderer must be valid (@ref Renderer::valid() == true).
         * @pre @p width and @p height have to be greater than 0.
         *
         * @note The dimensions are in pixels, a render target is not affected by the
         * renderer's content scale, refer to @ref RendererConfig::contentScale.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see Renderer
         * @see valid()
         * @see error_get()
         */
        RenderTarget(const Renderer& renderer, unsigned int width, unsigned int height);
        ~RenderTarget();

        RenderTarget(const RenderTarget&) = delete;
        RenderTarget& operator=(const RenderTarget&) = delete;

        RenderTarget(RenderTarget&&);
        RenderTarget& operator=(RenderTarget&&);

        /**
         * @brief Checks if the render target is valid and initialized.
         *
         * @return True if the render target and its textures are initialized, false otherwise.
         *
         * @see RenderTarget()
         * @see error_get()
         */
        bool valid() const;

        /**
         * @brief Gets the render target's color texture.
         *
         * The texture that was rendered into, which can be sampled from afterwards.
         *
         * @pre The render target must be valid (@ref valid() == true).
         *
         * @return Pointer to the render target's color @ref Texture, or nullptr if invalid.
         *
         * @note The texture is owned by the render target and must not be destroyed, it is
         * invalid after the render target is destroyed.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see Texture
         * @see valid()
         * @see error_get()
         */
        const Texture* texture_color_get() const;

        /**
         * @brief Gets the render target's depth texture.
         *
         * The depth and stencil attachment of the render target.
         *
         * @pre The render target must be valid (@ref valid() == true).
         *
         * @return Pointer to the render target's depth @ref Texture, or nullptr if invalid.
         *
         * @note The texture is owned by the render target and must not be destroyed, it is
         * invalid after the render target is destroyed.
         * @note Its format depends on the platform, refer to @ref Texture.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see Texture
         * @see valid()
         * @see error_get()
         */
        const Texture* texture_depth_get() const;
    };
}
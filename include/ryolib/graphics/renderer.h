#pragma once

#include <cstdint>

#include "basic_types.h"
#include "../math/math.h"

namespace ryo {
    // Forward declarations for structs
    struct Pipeline;
    struct Stencil;
    struct RenderTarget;
    struct Texture;
    struct Buffer;

    /**
     * @brief Backend-specific internal implementation struct.
     */
    struct InternalRenderer;

    /**
     * @brief Configuration of a renderer's framebuffer and graphics device.
     *
     * @see Renderer
     */
    struct RendererConfig {
        /// On Windows/Mac, the native OS window handle.
        /// On iOS/iPadOS, a native OS window handle with a pre-created metal layer view.
        /// On Playstation Vita, this value is ignored.
        void* nativeWindowHandle;

        /// Window's width in logical pixels, refer to @ref Window::size_get().
        /// On Playstation Vita, this value is ignored and hardcoded to be 960 pixels.
        int width;

        /// Window's height in logical pixels, refer to @ref Window::size_get().
        /// On Playstation Vita, this value is ignored and hardcoded to be 544 pixels.
        int height;

        /// Amount of render pixels per every logical pixels.
        /// Can be retrieved from @ref Window::hidpi_scale_get() if using the ryolib
        /// windowing subsystem.
        /// If the value is less than 1.0f, it's normalized to 1.0f.
        /// On Playstation Vita, this value is ignored.
        float contentScale = 1.0f;

        /// Whether presentation is synchronized to the display refresh.
        /// On iOS and Playstation Vita the platform controls presentation, so this
        /// property is ignored there and the vsync is set to true.
        bool vsync = true;
    };

    /**
     * @brief Draw state and overrides of draw functions other than draw_ex.
     *
     * Passed to the convenience draw functions, which turn it into a @ref DrawCall, which
     * makes it the place for the state that differs between draws. The members that aren't
     * set keep the state the draw function defaults to.
     *
     * @note The camera, pipeline and stencil are not owned and have to stay alive and valid
     * for as long as they are used to draw with.
     *
     * @see Renderer::draw_rect_color()
     * @see DrawCall
     */
    struct DrawSettings {
        /// Which triangle faces are discarded, refer to @ref CullMode.
        CullMode cullMode = CULL_MODE_BACK;

        /// Which winding order is the front facing one, refer to @ref WindingOrder.
        WindingOrder windingOrder = WINDING_ORDER_COUNTER_CLOCKWISE;

        /// How the triangles are filled, refer to @ref FillMode.
        FillMode fillMode = FILL_MODE_SOLID;

        /// How the depth attachment is tested against and written to, refer to @ref DepthMode.
        DepthMode depthMode = DEPTH_MODE_READ_WRITE;

        /**
         * @brief Camera to transform the drawn geometry's matrix with.
         *
         * The geometry's matrix is transformed by the camera's view and projection, refer
         * to @ref Camera.
         */
        const Camera* camera = nullptr;

        /**
         * @brief Pipeline to draw the geometry with instead of the default one.
         *
         * Its vertex layout has to match the vertex data of the geometry, refer to
         * @ref Pipeline and @ref DrawCall.
         */
        const Pipeline* pipelineOverride = nullptr;

        /// Stencil that masks the drawn geometry down to the shapes it collected, refer to @ref Stencil.
        const Stencil* stencil = nullptr;
    };

    /**
     * @brief Everything needed to submit geometry to the graphics device.
     *
     * The low level draw description, refer to @ref Renderer::draw_ex(). The convenience
     * draw functions build one of these from simpler arguments, refer to
     * @ref Renderer::draw_rect_texture() and @ref Renderer::draw_mesh_texture().
     *
     * @note Triangles are the only primitive type, the index buffer has to hold 32bit
     * indices and the vertex data has to match the vertex layout of the pipeline.
     */
    struct DrawCall {
        /// Pipeline the geometry is drawn with, has to be valid, refer to @ref Pipeline.
        const Pipeline& pipeline;

        /// Buffer holding the vertex data, has to be valid, refer to @ref Buffer.
        const Buffer& vertexBuffer;

        /**
         * @brief Distance between the vertices in the vertex buffer in bytes.
         *
         * Only used by the backends that build the vertex layout per draw call, the rest
         * take the stride from the pipeline's vertex layout, refer to @ref VertexLayoutType.
         */
        uint32_t vertexStride = 0;

        /// Buffer holding the 32bit triangle indices, has to be valid, refer to @ref Buffer.
        const Buffer& indexBuffer;

        /// Amount of indices to draw, has to be greater than 0.
        uint32_t indexCount = 0;

        /**
         * @brief Textures to sample from while drawing.
         *
         * Array of @ref textureCount texture pointers, bound to consecutive fragment texture
         * slots in order. Null when the pipeline's shader doesn't sample any.
         */
        const Texture** textures = nullptr;

        /// Array of @ref textureCount filtering modes, one per texture in @ref textures.
        SamplerType* samplerTypes = nullptr;

        /// Amount of entries in the @ref textures and @ref samplerTypes arrays.
        uint32_t textureCount = 0;

        /**
         * @brief Data bound as the vertex shader's uniform.
         *
         * The built-in shaders expect the model view projection matrix here, a
         * @ref Matrix4, refer to @ref DrawSettings::camera.
         */
        const void* vertexUniformData = nullptr;

        /// Size of the @ref vertexUniformData in bytes.
        size_t vertexUniformDataSize = 0;

        /**
         * @brief Data bound as the fragment shader's uniform.
         *
         * The built-in shaders expect the tint color here, a @ref Color, refer to
         * @ref Renderer::draw_rect_texture().
         */
        const void* fragmentUniformData = nullptr;

        /// Size of the @ref fragmentUniformData in bytes.
        size_t fragmentUniformDataSize = 0;

        /// Which triangle faces are discarded, refer to @ref CullMode.
        CullMode cullMode = CULL_MODE_BACK;

        /// Which winding order is the front facing one, refer to @ref WindingOrder.
        WindingOrder windingOrder = WINDING_ORDER_COUNTER_CLOCKWISE;

        /// How the triangles are filled, refer to @ref FillMode.
        FillMode fillMode = FILL_MODE_SOLID;

        /// How the depth attachment is tested against and written to, refer to @ref DepthMode.
        DepthMode depthMode = DEPTH_MODE_READ_WRITE;

        /// Stencil that masks the geometry down to the shapes it collected, refer to @ref Stencil.
        const Stencil* stencil = nullptr;
    };

    /**
     * @brief Owns the graphics device and the window's framebuffer, and everything that has to
     * be submitted as a unit, a frame. Drawing is organized in two nested scopes:
     *
     * - a frame, @ref frame_begin() to @ref frame_end(), which acquires the window's
     *   drawable and presents it,
     * - a render pass inside a frame, @ref draw_pass_begin() to @ref draw_pass_end(),
     *   which renders into the window's framebuffer (a null render target) or into a
     *   @ref RenderTarget.
     *
     * Both scopes have to be entered and left in order, they cannot be nested into
     * themselves and everything submitted outside of them fails.
     *
     * @note Resources created from a renderer (@ref Texture, @ref Buffer, @ref Pipeline,
     * @ref RenderTarget and @ref Stencil) use its device and have to be destroyed before
     * the renderer they were created from.
     *
     * @see RendererConfig
     * @see valid()
     * @see frame_begin()
     * @see frame_end()
     * @see draw_pass_begin()
     * @see draw_pass_end()
     */
    struct Renderer {
        InternalRenderer* internal = nullptr;

        /**
         * @brief Creates a renderer along with its own graphics device.
         *
         * @param[in] config Configuration of the window's framebuffer and the device.
         *
         * @warning Always verify construction success using @ref valid(). In case of
         * failure, call @ref error_get() for error diagnostics and discard the object.
         *
         * @see RendererConfig
         * @see valid()
         * @see error_get()
         */
        Renderer(const RendererConfig& config);

        /**
         * @brief Creates a renderer that shares the device of another renderer.
         *
         * Resources created with this renderer can be used with the @p renderer it shares
         * the device with, and the other way around. Resources like Texture and Buffer created
         * with a renderer can be used with any other renderer with the same graphics device.
         *
         * @param[in] config   Configuration of the window's framebuffer and the device.
         * @param[in] renderer Renderer to share the graphics device with.
         *
         * @pre The @p renderer must be valid (@ref Renderer::valid() == true).
         *
         * @warning Always verify construction success using @ref valid(). In case of
         * failure, call @ref error_get() for error diagnostics and discard the object.
         *
         * @see RendererConfig
         * @see Renderer::valid()
         * @see valid()
         * @see error_get()
         */
        Renderer(const RendererConfig& config, const Renderer& renderer);
        ~Renderer();

        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;

        Renderer(Renderer&&);
        Renderer& operator=(Renderer&&);

        /**
         * @brief Checks if the renderer is valid and initialized.
         *
         * @return True if the graphics device and all of the renderer's resources are
         * initialized, false otherwise.
         *
         * @see Renderer()
         * @see error_get()
         */
        bool valid() const;

        /**
         * @brief Resizes the window's framebuffer.
         *
         * The width and height are in logical pixels, so they're multiplied by the renderer's
         * content scale to get the render resolution, refer to @ref RendererConfig::contentScale.
         *
         * @param[in] width  New width in logical pixels.
         * @param[in] height New height in logical pixels.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         * @pre @p width and @p height have to be greater than 0.
         *
         * @return True if the resize completed successfully, false on failure or if the new
         * size is the current one.
         *
         * @note On Playstation Vita, this function call is ignored and always returns true,
         * as the system doesn't support resizing the renderer.
         * @note The platform owns the window's size and can resize it at any time, which the
         * framebuffer follows, so this is only needed when the size has to change ahead of
         * the platform doing it.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see error_get()
         * @see size_get()
         */
        bool resize(unsigned int width, unsigned int height);

        /**
         * @brief Gets the window's framebuffer size.
         *
         * @param[out] outWidth  The framebuffer's width in physical pixels.
         * @param[out] outHeight The framebuffer's height in physical pixels.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         *
         * @return True on success, false if the renderer is invalid.
         *
         * @note This is the render resolution, not the window's logical size, it differs from
         * it by the renderer's content scale, refer to @ref RendererConfig::contentScale.
         * @note If the return value is false, the values weren't changed.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see resize()
         * @see error_get()
         */
        bool size_get(unsigned int& outWidth, unsigned int& outHeight) const;

        /**
         * @brief Gets the renderer's content scale.
         *
         * The content scale is a multiplier by which values like the logical width and height in
         * @ref resize() are multiplied by and represents the amount of physical pixels per each
         * logical pixel. This value is initially set in @ref RendererConfig::contentScale during
         * initial creation of the renderer. This value is never less than 1.0f.
         *
         * @param[out] outScale Current content scale.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         *
         * @return True if the content scale output has been written successfully, false otherwise.
         *
         * @note On Playstation Vita, the scale is always 1.0f.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see error_get()
         * @see Renderer()
         * @see RendererConfig
         */
        bool content_scale_get(float& outScale);

        /**
         * @brief Sets the renderer's content scale.
         *
         * The content scale is a multiplier by which values like the logical width and height in
         * @ref resize() are multiplied by and represents the amount of physical pixels per each
         * logical pixel. Changing this value to a different one will cause the renderer to resize
         * automatically, since the actual resolution is scaled by this value.
         *
         * @param[in] scale Requested content scale.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         *
         * @return True if the content scale has been changed successfully or was unaltered, false otherwise.
         *
         * @note On Playstation Vita, this function call will be ignored and return true, as
         * the system doesn't support content scale.
         * @note If the provided value is less than 1.0f, the value is normalized to 1.0f.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see error_get()
         * @see Renderer()
         * @see RendererConfig
         */
        bool content_scale_set(float scale);

        /**
         * @brief Checks whether presentation is synchronized to the display refresh.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         *
         * @param[out] outEnabled Current vsync state.
         *
         * @return True on success, false if the renderer is invalid.
         *
         * @note On iOS and Playstation Vita this always reports true because the
         *       platform controls presentation.
         *
         * @see valid()
         * @see vsync_set()
         */
        bool vsync_get(bool& outEnabled) const;

        /**
         * @brief Enables or disables presentation synchronization.
         *
         * @param[in] enabled Whether to synchronize presentation to the display refresh.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         *
         * @return True if the state was applied or was already set, false otherwise.
         *
         * @note On iOS and Playstation Vita, disabling vsync is not supported and
         *       returns false with an error retrievable via @ref error_get().
         *
         * @see valid()
         * @see vsync_get()
         */
        bool vsync_set(bool enabled);

        /**
         * @brief Begins a frame.
         *
         * Acquires the window's drawable and starts recording into it, everything drawn
         * until @ref frame_end() ends up in it. Has to be called once per frame and can't
         * be called while a frame is already in progress.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see frame_end()
         * @see error_get()
         */
        void frame_begin();

        /**
         * @brief Ends a frame and presents it.
         *
         * Submits everything recorded since @ref frame_begin() and presents it to the
         * window. Has to be called once per frame and can't be called while no frame is in
         * progress.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         * @pre A frame has to be in progress, @ref frame_begin() has to be called first.
         *
         * @return True if the frame was submitted and presented successfully, false on failure.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see frame_begin()
         * @see error_get()
         */
        bool frame_end();

        /**
         * @brief Gets a built-in pipeline.
         *
         * The renderer owns a pipeline for each built-in shader, this returns them so that
         * they can be used in @ref DrawCall::pipeline or @ref DrawSettings::pipelineOverride
         * instead of creating an equivalent @ref Pipeline.
         *
         * Built-in pipeline specifics:
         * - @ref BuiltinPipeline::BUILTIN_PIPELINE_COLOR: Vertex layout @ref PositionVertex, vertex uniform @ref Matrix4 (MVP matrix), fragment uniform @ref Color (tint).
         * - @ref BuiltinPipeline::BUILTIN_PIPELINE_TEXTURE: Vertex layout @ref PositionUVVertex, vertex uniform @ref Matrix4 (MVP matrix), fragment uniform @ref Color (tint), 1 texture.
         * - @ref BuiltinPipeline::BUILTIN_PIPELINE_STENCIL: Vertex layout @ref PositionVertex, vertex uniform @ref Matrix4 (MVP matrix).
         *
         * @param[in] builtinPipeline The built-in pipeline to get.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         *
         * @return Const reference to the requested built-in @ref Pipeline, or an invalid one
         * (which fails @ref Pipeline::valid()) if the renderer is invalid.
         *
         * @note The returned pipeline is owned by the renderer and must not be destroyed.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see BuiltinPipeline
         * @see Pipeline
         * @see error_get()
         */
        const Pipeline& pipeline_builtin_get(BuiltinPipeline builtinPipeline) const;

        /**
         * @brief Begins a render pass.
         *
         * Starts recording into the window's framebuffer, or into the color and depth
         * textures of a render target, until @ref draw_pass_end() is called. Has to be
         * called inside a frame and can't be called while a render pass is already open.
         *
         * @param[in] renderTarget Render target to render into, or nullptr for the window's
         * framebuffer.
         * @param[in] clearColor   Color to clear the color, depth and stencil attachments to
         * before rendering, or nullptr to keep their current contents.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         * @pre A frame has to be in progress, @ref frame_begin() has to be called first.
         *
         * @note A render pass has to be opened and closed around the draw calls made into
         * the same attachment, several passes into the same render target can be done in
         * one frame.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see draw_pass_end()
         * @see RenderTarget
         * @see error_get()
         */
        void draw_pass_begin(RenderTarget* renderTarget, const Color* clearColor);

        /**
         * @brief Ends the current render pass.
         *
         * Stops recording into the attachments of the render pass opened by
         * @ref draw_pass_begin(). Has to be called inside a frame and can't be called while
         * no render pass is open.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         * @pre A frame has to be in progress, @ref frame_begin() has to be called first.
         * @pre A render pass has to be open, @ref draw_pass_begin() has to be called first.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see draw_pass_begin()
         * @see error_get()
         */
        void draw_pass_end();

        /**
         * @brief Submits a draw call.
         *
         * Draws indexed triangles from the draw call's vertex and index buffers with its
         * pipeline, textures and state, which is what the other draw functions do as well.
         *
         * @param[in] draw The draw call to submit.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         * @pre A frame has to be in progress, @ref frame_begin() has to be called first.
         * @pre A render pass has to be open, @ref draw_pass_begin() has to be called first.
         * @pre The draw call's pipeline, vertex buffer and index buffer must be valid, and
         * @ref DrawCall::indexCount has to be greater than 0.
         *
         * @return True if the draw call was submitted successfully, false on failure.
         *
         * @note Triangles are the only primitive type, refer to @ref DrawCall.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see DrawCall
         * @see valid()
         * @see error_get()
         */
        bool draw_ex(const DrawCall& draw) const;

        /**
         * @brief Draws a solid colored rectangle.
         *
         * Draws a unit quad, transformed by the matrix and filled with the color.
         * By default uses @ref BuiltinPipeline::BUILTIN_PIPELINE_COLOR (or @ref DrawSettings::pipelineOverride),
         * binding the transformed model-view-projection matrix as the vertex uniform and @p color as the fragment uniform.
         *
         * @param[in] color    Color to fill the rectangle with.
         * @param[in] matrix   Transformation matrix of the rectangle.
         * @param[in] settings Draw state and overrides, or nullptr for the defaults.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         * @pre A frame has to be in progress, @ref frame_begin() has to be called first.
         * @pre A render pass has to be open, @ref draw_pass_begin() has to be called first.
         *
         * @return True if the rectangle was drawn successfully, false on failure.
         *
         * @note When @p settings provides a camera, the matrix is transformed by its view and
         * projection, using the aspect ratio of the current render target.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see draw_rect_texture()
         * @see DrawSettings
         * @see Camera
         * @see error_get()
         */
        bool draw_rect_color(const Color& color, const Matrix4& matrix, const DrawSettings* settings = nullptr) const;

        /**
         * @brief Draws a texture mapped rectangle.
         *
         * Draws a unit quad, transformed by the matrix, mapped with the texture's coordinates
         * and tinted with the color.
         * By default uses @ref BuiltinPipeline::BUILTIN_PIPELINE_TEXTURE (or @ref DrawSettings::pipelineOverride),
         * binding the transformed model-view-projection matrix as the vertex uniform, @p color as the fragment uniform,
         * and @p texture with @p samplerType into texture slot 0.
         *
         * @param[in] texture     Texture to map onto the rectangle.
         * @param[in] samplerType Filtering used while sampling the texture.
         * @param[in] color       Color to tint the texture with.
         * @param[in] matrix      Transformation matrix of the rectangle.
         * @param[in] settings    Draw state and overrides, or nullptr for the defaults.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         * @pre The @p texture must be valid (@ref Texture::valid() == true).
         * @pre A frame has to be in progress, @ref frame_begin() has to be called first.
         * @pre A render pass has to be open, @ref draw_pass_begin() has to be called first.
         *
         * @return True if the rectangle was drawn successfully, false on failure.
         *
         * @note When @p settings provides a camera, the matrix is transformed by its view and
         * projection, using the aspect ratio of the current render target.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see draw_rect_color()
         * @see Texture
         * @see SamplerType
         * @see error_get()
         */
        bool draw_rect_texture(const Texture& texture, SamplerType samplerType, const Color& color, const Matrix4& matrix, const DrawSettings* settings = nullptr) const;

        /**
         * @brief Draws a texture mapped mesh.
         *
         * Draws indexed triangles from the vertex and index buffers, transformed by the
         * matrix, mapped with the texture's coordinates and tinted with the color. The vertex
         * data has to match the vertex layout of the pipeline used, refer to @ref DrawCall.
         * By default uses @ref BuiltinPipeline::BUILTIN_PIPELINE_TEXTURE (or @ref DrawSettings::pipelineOverride),
         * binding the transformed model-view-projection matrix as the vertex uniform, @p color as the fragment uniform,
         * and @p texture with @p samplerType into texture slot 0.
         *
         * @param[in] vertexBuffer Buffer holding the vertex data.
         * @param[in] indexBuffer  Buffer holding the triangle indices.
         * @param[in] indexCount   Amount of indices to draw.
         * @param[in] texture      Texture to map onto the mesh.
         * @param[in] samplerType  Filtering used while sampling the texture.
         * @param[in] color        Color to tint the mesh with.
         * @param[in] matrix       Transformation matrix of the mesh.
         * @param[in] settings     Draw state and overrides, or nullptr for the defaults.
         *
         * @pre The renderer must be valid (@ref valid() == true).
         * @pre The @p vertexBuffer and @p indexBuffer must be valid
         * (@ref Buffer::valid() == true).
         * @pre The @p texture must be valid (@ref Texture::valid() == true).
         * @pre @p indexCount has to be greater than 0.
         * @pre A frame has to be in progress, @ref frame_begin() has to be called first.
         * @pre A render pass has to be open, @ref draw_pass_begin() has to be called first.
         *
         * @return True if the mesh was drawn successfully, false on failure.
         *
         * @note The index buffer has to hold 32bit indices.
         * @note When @p settings provides a camera, the matrix is transformed by its view and
         * projection, using the aspect ratio of the current render target.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see draw_rect_texture()
         * @see Buffer
         * @see BufferType
         * @see error_get()
         */
        bool draw_mesh_texture(const Buffer& vertexBuffer, const Buffer& indexBuffer, uint32_t indexCount, const Texture& texture, SamplerType samplerType, const Color& color, const Matrix4& matrix, const DrawSettings* settings = nullptr) const;
    };
}

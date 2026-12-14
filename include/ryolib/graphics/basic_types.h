#pragma once

#include "../math/vector3.h"

namespace ryo {
    /**
     * @brief Color, in linear RGBA.
     *
     * Every channel is from 0.0f to 1.0f, where 0.0f is none of the channel and 1.0f is
     * all of it. The alpha channel is only used while blending, refer to @ref BlendMode.
     */
    struct Color {
        float r; ///< Red channel, from 0.0f to 1.0f.
        float g; ///< Green channel, from 0.0f to 1.0f.
        float b; ///< Blue channel, from 0.0f to 1.0f.
        float a; ///< Alpha channel, from 0.0f (transparent) to 1.0f (opaque).
    };

    /**
     * @brief Vertex with a position, the smallest vertex layout.
     *
     * Matches @ref VertexLayoutType::VERTEX_LAYOUT_POSITION.
     */
    struct PositionVertex {
        float position[3]; ///< Position of the vertex in world units.
    };

    /**
     * @brief Vertex with a position and texture coordinates.
     *
     * Matches @ref VertexLayoutType::VERTEX_LAYOUT_POSITION_UV, which is the default
     * vertex layout of a pipeline, refer to @ref PipelineDesc.
     */
    struct PositionUVVertex {
        float position[3]; ///< Position of the vertex in world units.
        float uv[2];       ///< Texture coordinates, from 0.0f to 1.0f.
    };

    /**
     * @brief Camera projection types.
     *
     * @see Camera
     * @see CameraProjectionType
     */
    enum CameraProjectionType {
        CAMERA_PROJECTION_TYPE_ORTHOGRAPHIC, ///< Parallel projection without perspective distortion.
        CAMERA_PROJECTION_TYPE_PERSPECTIVE   ///< Projection with perspective distortion.
    };

    /**
     * @brief Camera, the view and projection geometry drawn with.
     *
     * When a camera is provided to a draw call, refer to @ref DrawSettings::camera, the
     * matrix of the geometry is transformed by the camera's view and projection, otherwise
     * it's used as it is, which is how 2D interfaces are usually drawn.
     *
     * @note The projection's aspect ratio is taken from the render target being drawn into,
     * so changing a camera's size has to be followed by redrawing, the aspect ratio itself
     * isn't part of the camera.
     */
    struct Camera {
        /// Position of the camera in world units.
        Vector3 position;

        /**
         * @brief Target the camera looks at.
         *
         * The view matrix is built from the position, the target and the up vector, refer
         * to @ref Matrix4::look_at.
         */
        Vector3 target;

        /// Up direction of the camera, shouldn't be parallel to the view direction.
        Vector3 up;

        /// Projection used for the view.
        CameraProjectionType projectionType;

        /// Vertical field of view in degrees, only used for @ref CameraProjectionType::CAMERA_PROJECTION_TYPE_PERSPECTIVE.
        float fovY;

        /// Height of the view in world units, only used for @ref CameraProjectionType::CAMERA_PROJECTION_TYPE_ORTHOGRAPHIC.
        float orthographicSize;

        /// Distance to the near clipping plane, in world units.
        float nearPlane;

        /// Distance to the far clipping plane, in world units.
        float farPlane;
    };

    /**
     * @brief Pixel layouts supported by textures.
     *
     * All formats are 4 bytes per pixel.
     *
     * @see TextureDesc
     * @see Texture
     */
    enum TexturePixelFormat {
        TEXTURE_PIXEL_FORMAT_RGBA8_UNORM, ///< Red, green, blue, alpha in memory order.
        TEXTURE_PIXEL_FORMAT_BGRA8_UNORM  ///< Blue, green, red, alpha in memory order.
    };

    /**
     * @brief Texture sampler types.
     *
     * Texture filtering, the minification (texture smaller on screen) and magnification
     * (texture larger on screen) filters can be picked independently, refer to
     * @ref DrawCall::samplerTypes.
     *
     * @see DrawCall
     * @see SamplerType
     */
    enum SamplerType {
        SAMPLER_TYPE_NEAREST,                ///< Nearest filtering while minifying and magnifying.
        SAMPLER_TYPE_LINEAR,                 ///< Linear filtering while minifying and magnifying.
        SAMPLER_TYPE_MIN_NEAREST_MAG_LINEAR, ///< Nearest filtering while minifying, linear while magnifying.
        SAMPLER_TYPE_MIN_LINEAR_MAG_NEAREST  ///< Linear filtering while minifying, nearest while magnifying.
    };

    /**
     * @brief Buffer types.
     *
     * @see Buffer
     * @see BufferType
     */
    enum BufferType {
        BUFFER_TYPE_VERTEX, ///< Buffer holding vertex data.
        BUFFER_TYPE_INDEX   ///< Buffer holding triangle indices.
    };

    /**
     * @brief Vertex layouts.
     *
     * The layout of the vertex data in a buffer, which has to match the vertex layout of
     * the pipeline the buffer is drawn with, refer to @ref DrawCall and @ref PositionVertex.
     *
     * @see VertexLayoutType
     * @see DrawCall
     */
    enum VertexLayoutType {
        VERTEX_LAYOUT_POSITION,   ///< Positions only, @ref PositionVertex.
        VERTEX_LAYOUT_POSITION_UV ///< Positions and texture coordinates, @ref PositionUVVertex.
    };

    /**
     * @brief Blend modes.
     *
     * How the fragments written by a draw call are combined with the ones already in the
     * render target, refer to @ref PipelineDesc::blendMode.
     *
     * @see BlendMode
     * @see PipelineDesc
     */
    enum BlendMode {
        BLEND_MODE_OPAQUE,  ///< Fragments overwrite the render target.
        BLEND_MODE_ALPHA,   ///< Fragments are blended by their alpha, refer to @ref Color.
        BLEND_MODE_ADDITIVE ///< Fragments are added to the render target.
    };

    /**
     * @brief Built-in shaders.
     *
     * The shaders the built-in pipelines are compiled from, refer to @ref PipelineDesc::shader.
     *
     * @see BuiltinShader
     * @see BuiltinPipeline
     * @see PipelineDesc
     */
    enum BuiltinShader {
        BUILTIN_SHADER_TEXTURE, ///< Shader that samples a texture and tints it with a color.
        BUILTIN_SHADER_COLOR,   ///< Shader that fills geometry with a solid color.
        BUILTIN_SHADER_STENCIL  ///< Shader the stencil shapes are rasterized with.
    };

    /**
     * @brief Built-in pipelines.
     *
     * Built-in pipeline configurations owned by the renderer:
     * - @ref BUILTIN_PIPELINE_COLOR: Vertex layout @ref PositionVertex (@ref VERTEX_LAYOUT_POSITION). Expects MVP matrix (@ref Matrix4) as vertex uniform and tint color (@ref Color) as fragment uniform.
     * - @ref BUILTIN_PIPELINE_TEXTURE: Vertex layout @ref PositionUVVertex (@ref VERTEX_LAYOUT_POSITION_UV). Expects MVP matrix (@ref Matrix4) as vertex uniform, tint color (@ref Color) as fragment uniform, and 1 texture with sampler.
     * - @ref BUILTIN_PIPELINE_STENCIL: Vertex layout @ref PositionVertex (@ref VERTEX_LAYOUT_POSITION). Expects MVP matrix (@ref Matrix4) as vertex uniform.
     *
     * @see Renderer::pipeline_builtin_get()
     * @see BuiltinPipeline
     */
    enum BuiltinPipeline {
        BUILTIN_PIPELINE_COLOR,   ///< Pipeline that draws solid colored geometry.
        BUILTIN_PIPELINE_TEXTURE, ///< Pipeline that draws texture mapped geometry.
        BUILTIN_PIPELINE_STENCIL  ///< Pipeline the stencil shapes are rasterized with.
    };

    /**
     * @brief Face culling modes.
     *
     * Which triangle faces are discarded before rasterization, refer to
     * @ref DrawSettings::cullMode.
     *
     * @see CullMode
     * @see WindingOrder
     */
    enum CullMode {
        CULL_MODE_NONE,  ///< No faces are discarded.
        CULL_MODE_FRONT, ///< Front facing triangles are discarded.
        CULL_MODE_BACK   ///< Back facing triangles are discarded.
    };

    /**
     * @brief Triangle winding orders.
     *
     * Which winding order is the front facing one, refer to @ref DrawSettings::windingOrder.
     *
     * @see WindingOrder
     * @see CullMode
     */
    enum WindingOrder {
        WINDING_ORDER_CLOCKWISE,        ///< Triangles wound clockwise are front facing.
        WINDING_ORDER_COUNTER_CLOCKWISE ///< Triangles wound counter clockwise are front facing.
    };

    /**
     * @brief Triangle fill modes.
     *
     * How triangles are filled after rasterization, refer to @ref DrawSettings::fillMode.
     *
     * @see FillMode
     */
    enum FillMode {
        FILL_MODE_SOLID,    ///< Triangles are filled.
        FILL_MODE_WIREFRAME ///< Triangles are drawn as line outlines of default triangles.
    };

    /**
     * @brief Depth testing and writing modes.
     *
     * How the depth of the drawn fragments is tested against and written to the depth
     * attachment, refer to @ref DrawSettings::depthMode.
     *
     * @see DepthMode
     */
    enum DepthMode {
        DEPTH_MODE_DISABLED,  ///< The depth attachment isn't used.
        DEPTH_MODE_READ,      ///< The depth attachment is tested against but not written to.
        DEPTH_MODE_READ_WRITE ///< The depth attachment is tested against and written to.
    };
}

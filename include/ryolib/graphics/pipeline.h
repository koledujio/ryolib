#pragma once

#include "basic_types.h"

namespace ryo {
    // Forward declarations
    struct Renderer;

    /**
     * @brief Backend-specific internal implementation struct,
     */
    struct InternalPipeline;

    /**
     * @brief Description of a pipeline to compile.
     *
     * @see Pipeline
     * @see PipelineDesc
     */
    struct PipelineDesc {
        /// Built-in shader to compile the pipeline from.
        BuiltinShader shader;

        /**
         * @brief Layout of the vertex data drawn with the pipeline.
         *
         * Has to match the layout of the vertex data in the buffers the pipeline is drawn
         * with, refer to @ref DrawCall.
         */
        VertexLayoutType vertexLayout = VERTEX_LAYOUT_POSITION_UV;

        /// How the drawn fragments are combined with the render target, refer to @ref BlendMode.
        BlendMode blendMode = BLEND_MODE_OPAQUE;
    };

    /**
     * @brief Pipeline, the compiled state a draw call is submitted with.
     *
     * A pipeline combines the shader, the vertex layout and the blend mode a draw call is
     * drawn with, refer to @ref PipelineDesc.
     */
    struct Pipeline {
        InternalPipeline* internal = nullptr;

        /**
         * @brief Creates an invalid pipeline.
         *
         * A pipeline that hasn't been compiled yet, which is the same state a moved from
         * pipeline is left in. It holds nothing and has to be assigned a compiled pipeline
         * before it's used, refer to @ref operator=().
         *
         * @note Invalid pipelines fail @ref valid() and can't be drawn with, refer to
         * @ref DrawCall::pipeline and @ref DrawSettings::pipelineOverride.
         *
         * @see valid()
         */
        Pipeline() = default;

        /**
         * @brief Compiles a pipeline for the given description.
         *
         * @param[in] renderer Renderer to create the pipeline with.
         * @param[in] desc     Description of the shader, vertex layout and blend mode.
         *
         * @pre The @p renderer must be valid (@ref Renderer::valid() == true).
         * @pre No frame has to be in progress on the @p renderer.
         *
         * @note The vertex layout of the pipeline determines the layout of the vertex data
         * in the buffer it's drawn with, refer to @ref DrawCall.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see PipelineDesc
         * @see Renderer
         * @see valid()
         * @see error_get()
         */
        Pipeline(const Renderer& renderer, const PipelineDesc& desc);
        ~Pipeline();

        Pipeline(const Pipeline&) = delete;
        Pipeline& operator=(const Pipeline&) = delete;

        Pipeline(Pipeline&&);
        Pipeline& operator=(Pipeline&&);

        /**
         * @brief Checks if the pipeline is valid and compiled.
         *
         * @return True if the pipeline is compiled and initialized, false otherwise.
         *
         * @note A pipeline is invalid until it's compiled, which is the case for a default
         * constructed one, a moved from one and the one @ref Renderer::pipeline_builtin_get()
         * returns on failure. Invalid pipelines hold nothing and can't be drawn with.
         *
         * @see Pipeline()
         * @see Renderer::pipeline_builtin_get()
         * @see error_get()
         */
        bool valid() const;
    };
}
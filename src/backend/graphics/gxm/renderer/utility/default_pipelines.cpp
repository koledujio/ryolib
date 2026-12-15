#include "../private.h"

namespace ryo {
    bool _createDefaultPipelines(InternalRenderer* intern, Renderer& renderer) {
        bool fail = false;

        PipelineDesc defaultColorPipelineDesc = {};
        defaultColorPipelineDesc.m_shader = BUILTIN_SHADER_COLOR;
        defaultColorPipelineDesc.m_vertexLayout = VERTEX_LAYOUT_POSITION;
        defaultColorPipelineDesc.blendMode = BLEND_MODE_OPAQUE;
        intern->defaultColorPipeline = new Pipeline(renderer, defaultColorPipelineDesc);
        if (!intern->defaultColorPipeline->valid()) {
            RYO_ASSERT(false, false, "Failed to create default color pipeline");
            delete intern->defaultColorPipeline;
            intern->defaultColorPipeline = nullptr;
            fail = true;
        }

        PipelineDesc defaultTexturePipelineDesc = {};
        defaultTexturePipelineDesc.m_shader = BUILTIN_SHADER_TEXTURE;
        defaultTexturePipelineDesc.m_vertexLayout = VERTEX_LAYOUT_POSITION_UV;
        defaultTexturePipelineDesc.blendMode = BLEND_MODE_OPAQUE;
        intern->defaultTexturePipeline = new Pipeline(renderer, defaultTexturePipelineDesc);
        if (!intern->defaultTexturePipeline->valid()) {
            RYO_ASSERT(false, false, "Failed to create default texture pipeline");
            delete intern->defaultTexturePipeline;
            intern->defaultTexturePipeline = nullptr;
            fail = true;
        }

        PipelineDesc m_stencilPipelineDesc = {};
        m_stencilPipelineDesc.m_shader = BUILTIN_SHADER_STENCIL;
        m_stencilPipelineDesc.m_vertexLayout = VERTEX_LAYOUT_POSITION;
        m_stencilPipelineDesc.blendMode = BLEND_MODE_OPAQUE;
        intern->stencilPipeline = new Pipeline(renderer, m_stencilPipelineDesc);
        if (!intern->stencilPipeline->valid()) {
            RYO_ASSERT(false, false, "Failed to create stencil pipeline");
            delete intern->stencilPipeline;
            intern->stencilPipeline = nullptr;
            fail = true;
        }

        return !fail;
    }
}
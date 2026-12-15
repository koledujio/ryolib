#include "../private.h"

namespace ryo {
    void _rendererInitPipelines(const Renderer& renderer, InternalRenderer &internalRenderer) {
        PipelineDesc colorDesc = {};
        colorDesc.m_shader = BUILTIN_SHADER_COLOR;
        colorDesc.m_vertexLayout = VERTEX_LAYOUT_POSITION;
        colorDesc.blendMode = BLEND_MODE_OPAQUE;
        internalRenderer.defaultColorPipeline = new Pipeline(renderer, colorDesc);
        RYO_ASSERT_VOID(internalRenderer.defaultColorPipeline->valid(), "Failed to create default color pipeline");

        PipelineDesc textureDesc = {};
        textureDesc.m_shader = BUILTIN_SHADER_TEXTURE;
        textureDesc.m_vertexLayout = VERTEX_LAYOUT_POSITION_UV;
        textureDesc.blendMode = BLEND_MODE_OPAQUE;
        internalRenderer.defaultTexturePipeline = new Pipeline(renderer, textureDesc);
        RYO_ASSERT_VOID(internalRenderer.defaultTexturePipeline->valid(), "Failed to create default texture pipeline");

        PipelineDesc stencilDesc = {};
        stencilDesc.m_shader = BUILTIN_SHADER_STENCIL;
        stencilDesc.m_vertexLayout = VERTEX_LAYOUT_POSITION;
        stencilDesc.blendMode = BLEND_MODE_OPAQUE;
        internalRenderer.stencilPipeline = new Pipeline(renderer, stencilDesc);
        RYO_ASSERT_VOID(internalRenderer.stencilPipeline->valid(), "Failed to create stencil pipeline");
    }
}
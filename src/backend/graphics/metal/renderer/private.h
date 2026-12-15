#pragma once

#include "../private.h"

namespace ryo {
    bool _rendererCreate(Renderer& renderer, const RendererConfig& config, id<MTLDevice> device);
    bool _rendererPipelineInit(Renderer& renderer, InternalRenderer& internalRenderer);
    void _rendererSamplerInit(InternalRenderer& internalRenderer);
    bool _rendererBuffersInit(Renderer& renderer, InternalRenderer& internalRenderer);
}
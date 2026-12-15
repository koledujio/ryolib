#include "../private.h"

namespace ryo {
    void _rendererReleaseWindowTargets(InternalRenderer& ir);
    bool _rendererCreateWindowTargets(InternalRenderer& ir, int width, int height);
    bool _rendererCreateDepthStencilState(InternalRenderer& ir);
    void _rendererInitPipelines(const Renderer& renderer, InternalRenderer& internalRenderer);
    InternalRenderer* _rendererCreate(const RendererConfig& config, ID3D11Device* device, ID3D11DeviceContext* context);
    void _createDefaultBuffers(const Renderer& renderer);
    bool _rendererCreateConstantBuffers(InternalRenderer& ir);
}
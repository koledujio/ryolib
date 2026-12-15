#include "../private.h"

namespace ryo {
    Matrix4 _computeCameraVp(const Camera& camera, float aspect);
    void _drawApplySettings(id<MTLRenderCommandEncoder> encoder, const DrawSettings* settings);
    id<MTLSamplerState> _samplerGetFromType(InternalRenderer& internalRenderer, SamplerType type);
    id<MTLTexture> _drawGetColorTexture(InternalRenderer& ir, RenderTarget* target);
    id<MTLTexture> _drawGetDepthTexture(InternalRenderer& ir, RenderTarget* target);
    id<MTLRenderPipelineState> _drawGetPso(const DrawSettings* settings, const Pipeline* defaultPipeline);
    void _drawGetTargetSize(const InternalRenderer& renderer, int& width, int& height);
}
#include "../private.h"

namespace ryo {
    void _drawApplySettings(SceGxmContext* context, const DrawSettings* settings);
    void _drawApplySamplerSettings(SceGxmTexture* texture, SamplerType samplerType);
    void _drawApplyDepthSettings(SceGxmContext* context, const DrawSettings* settings);
    void _drawActiveTargetSizeGet(const InternalRenderer& renderer, int& outWidth, int& outHeight);
    const Pipeline* _drawActivePipelineGet(const Pipeline* defaultPipeline, const DrawSettings* settings);
    Matrix4 _drawComputeMvp(const InternalRenderer& renderer, const Matrix4& modelMatrix, const DrawSettings* settings);
}
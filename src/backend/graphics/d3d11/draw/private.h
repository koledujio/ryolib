#include "../private.h"

namespace ryo {
    ID3D11SamplerState* _drawCreateSampler(ID3D11Device* device, SamplerType samplerType);
    ID3D11RasterizerState* _drawCreateRasterizer(ID3D11Device* device, const DrawSettings* settings);
    bool _drawBindPipeline(InternalRenderer& renderer, const Pipeline* pipeline, const DrawSettings* settings);
    const Pipeline* _drawSelectPipeline(const DrawSettings* settings, const Pipeline* defaultPipeline);
    Matrix4 _drawGetMvp(const InternalRenderer& renderer, const DrawSettings* settings, const Matrix4& matrix, int targetWidth, int targetHeight);
    bool _drawBindMvp(InternalRenderer& renderer, const Matrix4& mvp);
    bool _drawBindColor(InternalRenderer& renderer, const Color& color);
    bool _drawCreateDynamicBuffer(ID3D11Device* device, const void* data, UINT size, UINT bindFlags, ID3D11Buffer** result);
}
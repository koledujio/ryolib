#include "../private.h"

namespace ryo {
    bool _drawBindPipeline(InternalRenderer& renderer, const Pipeline* pipeline, const DrawSettings* settings) {
        if (!pipeline->valid()) return false;

        renderer.context->IASetInputLayout(pipeline->m_internal->inputLayout);
        renderer.context->VSSetShader(pipeline->m_internal->vertexShader, nullptr, 0);
        renderer.context->PSSetShader(pipeline->m_internal->pixelShader, nullptr, 0);
        renderer.context->OMSetBlendState(pipeline->m_internal->blendState, nullptr, 0xffffffff);

        ID3D11RasterizerState* rasterizer = _drawCreateRasterizer(renderer.device, settings);

        if (rasterizer) {
            renderer.context->RSSetState(rasterizer);
            rasterizer->Release();
        }

        return true;
    }

    const Pipeline* _drawSelectPipeline(const DrawSettings* settings, const Pipeline* defaultPipeline) {
        if (settings && settings->pipelineOverride) return settings->pipelineOverride;
        return defaultPipeline;
    }
}
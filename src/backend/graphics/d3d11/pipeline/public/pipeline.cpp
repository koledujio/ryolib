#include "../private.h"

#include <cstddef>
#include <cstddef>
#include <cstring>

namespace ryo {
    Pipeline::Pipeline(const Renderer& renderer, const PipelineDesc& desc) {
        RYO_ENSURE_VOID(renderer.valid(), "Invalid renderer");
        RYO_ENSURE_VOID(!renderer.m_internal->inFrame, "Renderer is in a frame");

        _ShaderSource vertexShader = _pipelineGetVertexShader(desc.m_shader);
        _ShaderSource pixelShader = _pipelineGetPixelShader(desc.m_shader);

        RYO_ASSERT_VOID(vertexShader.data != nullptr, "Vertex shader source is null");
        RYO_ASSERT_VOID(pixelShader.data != nullptr, "Pixel shader source is null");

        ID3DBlob* vertexBlob = nullptr;
        ID3DBlob* pixelBlob = nullptr;

#if GFX_HLSL_SOURCE_FALLBACK
        vertexBlob = _pipelineCompileShader(vertexShader);
        pixelBlob = _pipelineCompileShader(pixelShader);

        if (!vertexBlob || !pixelBlob) {
            if (vertexBlob) vertexBlob->Release();
            if (pixelBlob) pixelBlob->Release();
            return;
        }
#else
        HRESULT hr = D3DCreateBlob(vertexShader.size, &vertexBlob);
        if (FAILED(hr)) {
            errorSet("Failed to create vertex blob HRESULT: 0x%08X", (unsigned int)hr);
            return;
        }
        memcpy(vertexBlob->GetBufferPointer(), vertexShader.data, vertexShader.size);

        hr = D3DCreateBlob(pixelShader.size, &pixelBlob);
        if (FAILED(hr)) {
            vertexBlob->Release();
            errorSet("Failed to create pixel blob HRESULT: 0x%08X", (unsigned int)hr);
            return;
        }
        memcpy(pixelBlob->GetBufferPointer(), pixelShader.data, pixelShader.size);
#endif

        InternalPipeline* intern = new InternalPipeline;

        intern->vertexLayout = desc.m_vertexLayout;

        HRESULT hr = renderer.m_internal->device->CreateVertexShader(
            vertexBlob->GetBufferPointer(),
            vertexBlob->GetBufferSize(),
            nullptr,
            &intern->vertexShader
        );

        if (FAILED(hr)) {
            errorSet("Failed to create vertex shader HRESULT: 0x%08X", static_cast<unsigned int>(hr));
            vertexBlob->Release();
            if (pixelBlob) pixelBlob->Release();
            delete intern;
            return;
        }

        hr = renderer.m_internal->device->CreatePixelShader(
            pixelBlob->GetBufferPointer(),
            pixelBlob->GetBufferSize(),
            nullptr,
            &intern->pixelShader
        );

        if (FAILED(hr)) {
            errorSet("Failed to create pixel shader HRESULT: 0x%08X", static_cast<unsigned int>(hr));
            vertexBlob->Release();
            pixelBlob->Release();
            _pipelineRelease(intern);
            return;
        }

        if(!_pipelineCreateInputLayout(desc.m_vertexLayout, *renderer.m_internal, *intern, vertexBlob, hr)) {
            errorSet("Failed to create input layout");
            vertexBlob->Release();
            pixelBlob->Release();
            _pipelineRelease(intern);
            return;
        }

        vertexBlob->Release();
        pixelBlob->Release();

        if (FAILED(hr)) {
            errorSet("Failed to create input layout HRESULT: 0x%08X", static_cast<unsigned int>(hr));
            _pipelineRelease(intern);
            return;
        }

        if (desc.m_shader == BUILTIN_SHADER_STENCIL) {
            D3D11_BLEND_DESC blendDesc = {};
            blendDesc.RenderTarget[0].BlendEnable = FALSE;
            blendDesc.RenderTarget[0].RenderTargetWriteMask = 0;
            HRESULT blendHr = renderer.m_internal->device->CreateBlendState(&blendDesc, &intern->blendState);
            if (FAILED(blendHr)) {
                errorSet("Failed to create stencil blend state HRESULT: 0x%08X", static_cast<unsigned int>(blendHr));
                _pipelineRelease(intern);
                return;
            }
        } else {
            if (!_pipelineCreateBlendState(renderer.m_internal->device, desc.blendMode, &intern->blendState)) {
                _pipelineRelease(intern);
                return;
            }
        }

        m_internal = intern;
    }

    Pipeline::~Pipeline() {
        if (!m_internal)
            return;

        _pipelineRelease(m_internal); // checks if exists and releases every thing inside of m_internal, then deletes m_internal
    }

    Pipeline::Pipeline(Pipeline&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    Pipeline& Pipeline::operator=(Pipeline&& other) {
        if (this == &other)
            return *this;

        if (m_internal) {
            _pipelineRelease(m_internal);
        }

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool Pipeline::valid() const {
        return (m_internal != nullptr &&
                m_internal->vertexShader != nullptr &&
                m_internal->pixelShader != nullptr &&
                m_internal->inputLayout != nullptr &&
                m_internal->blendState != nullptr);
    }
}
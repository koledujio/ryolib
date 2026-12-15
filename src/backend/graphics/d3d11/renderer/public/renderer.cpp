#include "../private.h"

#include <cstdio>

namespace ryo {
    Renderer::Renderer(const RendererConfig& config) {
        UINT creationFlags = 0;
#ifdef _DEBUG
        creationFlags |= D3D11_CREATE_DEVICE_DEBUG
#endif

        D3D_FEATURE_LEVEL featureLevels[] = { D3D_FEATURE_LEVEL_11_0 };
        D3D_FEATURE_LEVEL achivedFeatureLevel;
        ID3D11Device* device = nullptr;
        ID3D11DeviceContext* context = nullptr;

        HRESULT hr = D3D11CreateDevice(
            nullptr,
            D3D_DRIVER_TYPE_HARDWARE,
            nullptr,
            creationFlags,
            featureLevels,
            1,
            D3D11_SDK_VERSION,
            &device,
            &achivedFeatureLevel,
            &context
        );

        if (FAILED(hr)) {
            errorSet("Failed to create D3D11 Device HRESULT: 0x%08X", (unsigned int)hr);
            return;
        }

        InternalRenderer* intern = _rendererCreate(config, device, context);
        
        device->Release();
        context->Release();

        m_internal = intern;
        if (!m_internal)
            return;

        _rendererInitPipelines(*this, *m_internal);

        _createDefaultBuffers(*this);
    }

    Renderer::Renderer(const RendererConfig& config, const Renderer& renderer) {
        RYO_ENSURE_VOID(renderer.valid(), "Invalid base renderer");

        InternalRenderer* intern = _rendererCreate(config, renderer.m_internal->device, renderer.m_internal->context);

        m_internal = intern;
        if (!m_internal)
            return;

        _rendererInitPipelines(*this, *m_internal);

        _createDefaultBuffers(*this);
    }

    Renderer::~Renderer() {
        if (!m_internal)
            return;

        if (m_internal->quadVertexBuffer) delete m_internal->quadVertexBuffer;
        if (m_internal->quadIndexBuffer) delete m_internal->quadIndexBuffer;
        if (m_internal->quadUVVertexBuffer) delete m_internal->quadUVVertexBuffer;
        if (m_internal->quadUVIndexBuffer) delete m_internal->quadUVIndexBuffer;

        if (m_internal->defaultColorPipeline) delete m_internal->defaultColorPipeline;
        if (m_internal->defaultTexturePipeline) delete m_internal->defaultTexturePipeline;
        if (m_internal->stencilPipeline) delete m_internal->stencilPipeline;

        if (m_internal->vertexCB) m_internal->vertexCB->Release();
        if (m_internal->pixelCB) m_internal->pixelCB->Release();

        if (m_internal->colorView) m_internal->colorView->Release();
        if (m_internal->depthTexture) m_internal->depthTexture->Release();

        if (m_internal->stencilWriteState) m_internal->stencilWriteState->Release();
        for (int i = 0; i < 6; i++) {
            if (i < 3) {
                if (m_internal->depthStates[i])
                    m_internal->depthStates[i]->Release();
            } else {
                if (m_internal->stencilTestStates[i - 3])
                    m_internal->stencilTestStates[i - 3]->Release();
            }
        }

        constexpr unsigned int samplerTypeCount = 4;
        for (int i = 0; i < samplerTypeCount; i++) {
            if (m_internal->samplers[i])
                m_internal->samplers[i]->Release();
        }

        constexpr unsigned int cullingModeCount = 3;
        constexpr unsigned int fillModeCount = 2;
        constexpr unsigned int windingOrderCount = 2;
        for (int c = 0; c < cullingModeCount; c++) {
            for (int f = 0; f < fillModeCount; f++) {
                for (int w = 0; w < windingOrderCount; w++) {
                    if (m_internal->rasterizers[c][f][w])
                        m_internal->rasterizers[c][f][w]->Release();
                }
            }
        }

        if (m_internal->swapChain) m_internal->swapChain->Release();
        if (m_internal->context) m_internal->context->Release();
        if (m_internal->device) m_internal->device->Release();

        delete m_internal;
    }

    Renderer::Renderer(Renderer&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    Renderer& Renderer::operator=(Renderer&& other) {
        if (this == &other)
            return *this;
        
        if (m_internal) {
            if (m_internal->quadVertexBuffer) delete m_internal->quadVertexBuffer;
            if (m_internal->quadIndexBuffer) delete m_internal->quadIndexBuffer;
            if (m_internal->quadUVVertexBuffer) delete m_internal->quadUVVertexBuffer;
            if (m_internal->quadUVIndexBuffer) delete m_internal->quadUVIndexBuffer;

            if (m_internal->defaultColorPipeline) delete m_internal->defaultColorPipeline;
            if (m_internal->defaultTexturePipeline) delete m_internal->defaultTexturePipeline;
            if (m_internal->stencilPipeline) delete m_internal->stencilPipeline;

            if (m_internal->vertexCB) m_internal->vertexCB->Release();
            if (m_internal->pixelCB) m_internal->pixelCB->Release();

            if (m_internal->colorView) m_internal->colorView->Release();
            if (m_internal->depthTexture) m_internal->depthTexture->Release();

            if (m_internal->stencilWriteState) m_internal->stencilWriteState->Release();
            for (int i = 0; i < 6; i++) {
                if (i < 3) {
                    if (m_internal->depthStates[i])
                        m_internal->depthStates[i]->Release();
                } else {
                    if (m_internal->stencilTestStates[i - 3])
                        m_internal->stencilTestStates[i - 3]->Release();
                }
            }

            constexpr unsigned int samplerTypeCount = 4;
            for (int i = 0; i < samplerTypeCount; i++) {
                if (m_internal->samplers[i])
                    m_internal->samplers[i]->Release();
            }

            constexpr unsigned int cullingModeCount = 3;
            constexpr unsigned int fillModeCount = 2;
            constexpr unsigned int windingOrderCount = 2;
            for (int c = 0; c < cullingModeCount; c++) {
                for (int f = 0; f < fillModeCount; f++) {
                    for (int w = 0; w < windingOrderCount; w++) {
                        if (m_internal->rasterizers[c][f][w])
                            m_internal->rasterizers[c][f][w]->Release();
                    }
                }
            }

            if (m_internal->swapChain) m_internal->swapChain->Release();
            if (m_internal->context) m_internal->context->Release();
            if (m_internal->device) m_internal->device->Release();

            delete m_internal;
        }

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool Renderer::valid() const {
        return (m_internal != nullptr &&
                m_internal->device != nullptr &&
                m_internal->context != nullptr &&
                m_internal->swapChain != nullptr &&
                m_internal->colorView != nullptr &&
                m_internal->depthTexture != nullptr &&
                m_internal->depthView != nullptr &&
                m_internal->depthStates[0] != nullptr &&
                m_internal->depthStates[1] != nullptr &&
                m_internal->depthStates[2] != nullptr &&
                m_internal->stencilTestStates[0] != nullptr &&
                m_internal->stencilTestStates[1] != nullptr &&
                m_internal->stencilTestStates[2] != nullptr &&
                m_internal->stencilWriteState != nullptr &&
                m_internal->width > 0 &&
                m_internal->height > 0 &&
                m_internal->vertexCB != nullptr &&
                m_internal->pixelCB != nullptr
                );
    }

    bool Renderer::resize(unsigned int width, unsigned int height) {
        RYO_ENSURE(valid(), false, "Invalid renderer");

        // width and height are logical, the framebuffer is rendered at the content scale
        unsigned int pixelWidth = static_cast<unsigned int>(static_cast<float>(width) * m_internal->contentScale);
        unsigned int pixelHeight = static_cast<unsigned int>(static_cast<float>(height) * m_internal->contentScale);

        if (pixelWidth == static_cast<unsigned int>(m_internal->width) &&
            pixelHeight == static_cast<unsigned int>(m_internal->height)) {
            errorSet("Cannot resize renderer, new size and current size are the same");
            return false;
        }

        // ResizeBuffers requires every view of the old back buffer to be released first.
        m_internal->context->OMSetRenderTargets(0, nullptr, nullptr);
        _rendererReleaseWindowTargets(*m_internal);

        HRESULT hr = m_internal->swapChain->ResizeBuffers(
            0,
            pixelWidth,
            pixelHeight,
            DXGI_FORMAT_UNKNOWN,
            0
        );

        if (FAILED(hr)) {
            errorSet("Failed to resize swap chain HRESULT: 0x%08X", static_cast<unsigned int>(hr));
            return false;
        }

        if (!_rendererCreateWindowTargets(*m_internal, pixelWidth, pixelHeight)) {
            errorSet("Failed to recreate swap-chain render targets after resize");
            return false;
        }

        m_internal->width = pixelWidth;
        m_internal->height = pixelHeight;

        return true;
    }

    bool Renderer::sizeGet(unsigned int& outWidth, unsigned int& outHeight) const {
        RYO_ENSURE(valid(), false, "Invalid renderer");

        outWidth = static_cast<unsigned int>(m_internal->width);
        outHeight = static_cast<unsigned int>(m_internal->height);

        return true;
    }

    bool Renderer::contentScaleGet(float& outScale) {
        RYO_ENSURE(valid(), false, "Invalid renderer");

        outScale = m_internal->contentScale;

        return true;
    }

    bool Renderer::contentScaleSet(float scale) {
        RYO_ENSURE(valid(), false, "Invalid renderer");

        if (scale == m_internal->contentScale)
            return true;

        float old = m_internal->contentScale;
        m_internal->contentScale = scale < 1.0f ? 1.0f : scale;
        if (!resize(static_cast<unsigned int>(m_internal->width), static_cast<unsigned int>(m_internal->height))) {
            m_internal->contentScale = old;
            return false;
        }

        return true;
    }

    bool Renderer::vsyncGet(bool& outEnabled) const {
        RYO_ENSURE(valid(), false, "Invalid renderer");

        outEnabled = m_internal->vsync;
        return true;
    }

    bool Renderer::vsyncSet(bool enabled) {
        RYO_ENSURE(valid(), false, "Invalid renderer");

        m_internal->vsync = enabled;
        return true;
    }

    const Pipeline& Renderer::pipelineBuiltinGet(BuiltinPipeline builtinPipeline) const {
        static const Pipeline invalidPipeline;

        RYO_ENSURE(valid(), invalidPipeline, "Invalid renderer");

        switch (builtinPipeline) {
            case BUILTIN_PIPELINE_COLOR:
                return *m_internal->defaultColorPipeline;

            case BUILTIN_PIPELINE_TEXTURE:
                return *m_internal->defaultTexturePipeline;

            case BUILTIN_PIPELINE_STENCIL:
                return *m_internal->stencilPipeline;
        }

        errorSet("Invalid built-in pipeline type: %u", static_cast<unsigned int>(builtinPipeline));
        RYO_ASSERT_NORETURN(false, "Invalid built-in pipeline type");

        return invalidPipeline;
    }
}
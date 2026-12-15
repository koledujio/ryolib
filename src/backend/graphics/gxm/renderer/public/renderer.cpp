#include "../private.h"

#include <stdlib.h>
#include <cstdio>
#include <cstddef>
#include <cstdlib>

namespace ryo {
    bool g_gxmInitialized = false;

    Renderer::Renderer(const RendererConfig& config) {
        if (g_gxmInitialized) {
            errorSet("Cannot create more than one renderer on the PS Vita");
            return;
        }

        InternalRenderer* intern = new InternalRenderer();
        intern->width = DISPLAY_WIDTH;
        intern->height = DISPLAY_HEIGHT;
        intern->stride = 1024;

        SceGxmInitializeParams params = {};
        params.flags = 0;
        params.displayQueueMaxPendingCount = 2;
        params.displayQueueCallback = _displayCallback;
        params.displayQueueCallbackDataSize = sizeof(void *);
        params.parameterBufferSize = SCE_GXM_DEFAULT_PARAMETER_BUFFER_SIZE;

        SceInt32 result = sceGxmInitialize(&params);

        if (result < 0) {
            delete intern;
            errorSet("Failed to initialize GXM: 0x%08X", result);
            return;
        }
        g_gxmInitialized = true;
        
        if (!_initializeDisplayBuffers(intern) ||
            !_createContext(intern) ||
            !_createShaderPatcher(intern) ||
            !_createDefaultRenderTarget(intern) ||
            !_createDefaultDepthStencil(intern)
        ) {
            _rendererDestroy(intern);
            return;
        }

        m_internal = intern;

        _createDefaultPipelines(m_internal, *this);
        _createDefaultBuffers(m_internal, *this);
    }

    Renderer::Renderer(const RendererConfig& config, const Renderer& renderer) {
        errorSet("Cannot create more than one renderer on the PS Vita");
    }

    Renderer::~Renderer() {
        _rendererDestroy(m_internal);
    }

    Renderer::Renderer(Renderer&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    Renderer& Renderer::operator=(Renderer&& other) {
        if (this == &other)
            return *this;

        _rendererDestroy(m_internal);

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool Renderer::valid() const {
        return (
            m_internal != nullptr &&

            m_internal->context != nullptr &&
            m_internal->contextHostMem != nullptr &&
            m_internal->contextHostMemId >= 0 &&

            m_internal->shaderPatcher != nullptr &&
            m_internal->shaderPatcherBuffer != nullptr &&
            m_internal->shaderPatcherBufferId >= 0 &&

            m_internal->displayBuffers[0].data != nullptr &&
            m_internal->displayBuffers[0].memId >= 0 &&
            m_internal->displayBuffers[0].sync != nullptr &&

            m_internal->displayBuffers[1].data != nullptr &&
            m_internal->displayBuffers[1].memId >= 0 &&
            m_internal->displayBuffers[1].sync != nullptr &&

            m_internal->displayBuffers[2].data != nullptr &&
            m_internal->displayBuffers[2].memId >= 0 &&
            m_internal->displayBuffers[2].sync != nullptr
        ); // TODO: Improve this later, but it's fine enough for now
    }

    bool Renderer::sizeGet(unsigned int& outWidth, unsigned int& outHeight) const {
        RYO_ENSURE(valid(), false, "Invalid renderer");

        outWidth = static_cast<unsigned int>(m_internal->width);
        outHeight = static_cast<unsigned int>(m_internal->height);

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

    bool Renderer::resize(unsigned int width, unsigned int height) {
        RYO_ENSURE(valid(), false, "Invalid renderer");

        // TODO: figure out what to do with this function, for now nothing
        
        return true;
    }

    bool Renderer::contentScaleGet(float& outScale) {
        RYO_ENSURE(valid(), false, "Invalid renderer");

        outScale = 1.0f;

        return true;
    }

    bool Renderer::contentScaleSet(float scale) {
        RYO_ENSURE(valid(), false, "Invalid renderer");

        return true;
    }

    bool Renderer::vsyncGet(bool& outEnabled) const {
        RYO_ENSURE(valid(), false, "Invalid renderer");

        outEnabled = true;
        return true;
    }

    bool Renderer::vsyncSet(bool enabled) {
        RYO_ENSURE(valid(), false, "Invalid renderer");

        if (!enabled) {
            errorSet("Vsync cannot be disabled on Playstation Vita");
            return false;
        }
        return true;
    }
}
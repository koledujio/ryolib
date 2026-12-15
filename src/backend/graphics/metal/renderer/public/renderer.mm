#include "../private.h"

namespace ryo {
    Renderer::Renderer(const RendererConfig& config) {
        id<MTLDevice> device = MTLCreateSystemDefaultDevice();
        if (!device) {
            errorSet("Failed to create metal device");
            return;
        }

        _rendererCreate(*this, config, device);

        [device release];
    }

    Renderer::Renderer(const RendererConfig& config, const Renderer& renderer) {
        RYO_ENSURE_VOID(renderer.valid(), "Invalid renderer");

        id<MTLDevice> device = renderer.m_internal->device;
        if (!device) {
            errorSet("Failed to create shared metal device");
            return;
        }

        _rendererCreate(*this, config, device);
    }

    Renderer::~Renderer() {
        if (!m_internal)
            return;

        if (m_internal->metalLayer)
            [m_internal->metalLayer removeFromSuperlayer];

        if (m_internal->defaultColorPipeline)
            delete m_internal->defaultColorPipeline;
        
        if (m_internal->defaultTexturePipeline)
            delete m_internal->defaultTexturePipeline;
        
        if (m_internal->stencilPipeline)
            delete m_internal->stencilPipeline;

        if (m_internal->quadVertexBuffer)
            delete m_internal->quadVertexBuffer;

        if (m_internal->quadIndexBuffer)
            delete m_internal->quadIndexBuffer;

        if (m_internal->quadVertexBufferUV)
            delete m_internal->quadVertexBufferUV;

        if (m_internal->quadIndexBufferUV)
            delete m_internal->quadIndexBufferUV;

        for (int i = 0; i < 3; i++) {
            if (m_internal->depthStates[i])
                [m_internal->depthStates[i] release];
            if (m_internal->stencilTestStates[i])
                [m_internal->stencilTestStates[i] release];
        }

        if (m_internal->stencilWriteState)
            [m_internal->stencilWriteState release];

        if (m_internal->mainWindowDepthTexture)
            [m_internal->mainWindowDepthTexture release];

        if (m_internal->nearestSampler)
            [m_internal->nearestSampler release];

        if (m_internal->linearSampler)
            [m_internal->linearSampler release];

        if (m_internal->minNearestMagLinearSampler)
            [m_internal->minNearestMagLinearSampler release];

        if (m_internal->minLinearMagNearestSampler)
            [m_internal->minLinearMagNearestSampler release];

        if (m_internal->shaderLibrary)
            [m_internal->shaderLibrary release];

        if (m_internal->autoreleasePool)
            [m_internal->autoreleasePool drain];

        if (m_internal->queue)
            [m_internal->queue release];

        if (m_internal->device)
            [m_internal->device release];

        delete m_internal;
    }

    bool Renderer::valid() const {
        return (m_internal != nullptr &&
                m_internal->device != nil &&
                m_internal->queue != nil &&
                m_internal->shaderLibrary != nil &&
                m_internal->depthStates[0] != nil &&
                m_internal->mainWindowDepthTexture != nil &&
                m_internal->nearestSampler != nil &&
                m_internal->linearSampler != nil &&
                m_internal->minNearestMagLinearSampler != nil &&
                m_internal->minLinearMagNearestSampler != nil &&
                m_internal->metalLayer != nullptr);
    }

    bool Renderer::resize(unsigned int width, unsigned int height) {
        RYO_ENSURE(valid(), false, "Invalid renderer");

        // width and height are logical, the framebuffer is rendered at the content scale
        unsigned int pixelWidth = static_cast<unsigned int>(static_cast<float>(width) * m_internal->contentScale);
        unsigned int pixelHeight = static_cast<unsigned int>(static_cast<float>(height) * m_internal->contentScale);

        if (pixelWidth == static_cast<unsigned int>(m_internal->width) &&
            pixelHeight == static_cast<unsigned int>(m_internal->height)) {
            errorSet("Failed to resize renderer, new size and current size are the same");
            return false;
        }

        _rendererSetLayerSize(*m_internal, pixelWidth, pixelHeight);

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
        if(!resize(static_cast<unsigned int>(m_internal->width), static_cast<unsigned int>(m_internal->height))) {
            m_internal->contentScale = old;
            return false;
        }

        return true;
    }

    bool Renderer::vsyncGet(bool& outEnabled) const {
        RYO_ENSURE(valid(), false, "Invalid renderer");

#if defined(RYO_APPLE_IOS) || TARGET_OS_IPHONE
        outEnabled = true;
#else
        outEnabled = m_internal->vsync;
#endif
        return true;
    }

    bool Renderer::vsyncSet(bool enabled) {
        RYO_ENSURE(valid(), false, "Invalid renderer");

#if defined(RYO_APPLE_IOS) || TARGET_OS_IPHONE
        if (!enabled) {
            errorSet("Vsync cannot be disabled on iOS");
            return false;
        }
        return true;
#else
        m_internal->vsync = enabled;
        m_internal->metalLayer.displaySyncEnabled = enabled ? YES : NO;
        return true;
#endif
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

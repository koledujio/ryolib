#include "../private.h"

namespace ryo {
    RenderTarget::RenderTarget(const Renderer& renderer, unsigned int width, unsigned int height) {
        RYO_ENSURE_VOID(renderer.valid(), "Invalid renderer");
        RYO_ENSURE_VOID(width > 0 && height > 0, "Invalid render target dimensions");
        RYO_ENSURE_VOID(!renderer.m_internal->inFrame, "Renderer is in a frame");

        InternalRenderTarget* intern = new InternalRenderTarget;
        if (!_renderTargetCreateTextures(renderer.m_internal->device, width, height, *intern)) { // error logs are in this function
            delete intern;
            return;
        }

        m_internal = intern;
    }

    RenderTarget::~RenderTarget() {
        if (!m_internal)
            return;

        _renderTargetRelease(*m_internal);

        delete m_internal;
    }

    RenderTarget::RenderTarget(RenderTarget&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    RenderTarget& RenderTarget::operator=(RenderTarget&& other) {
        if (this == &other)
            return *this;

        if (m_internal) {
            _renderTargetRelease(*m_internal);

            delete m_internal;
        }

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool RenderTarget::valid() const {
        return (m_internal != nullptr &&
                m_internal->colorView != nullptr &&
                m_internal->depthView != nullptr &&
                m_internal->colorTexture != nullptr &&
                m_internal->depthTexture != nullptr &&
                m_internal->width > 0 &&
                m_internal->height > 0);
    }

    const Texture* RenderTarget::textureColorGet() const {
        RYO_ENSURE(valid(), nullptr, "Invalid render target");

        return m_internal->colorTexture;
    }

    const Texture* RenderTarget::textureDepthGet() const {
        RYO_ENSURE(valid(), nullptr, "Invalid render target");

        return m_internal->depthTexture;
    }
} 
#include "../private.h"

namespace ryo {
    RenderTarget::RenderTarget(const Renderer& renderer, unsigned int width, unsigned int height) {
        RYO_ENSURE_VOID(renderer.valid(), "Invalid renderer");

        InternalRenderTarget* intern = new InternalRenderTarget;
        if (!_renderTargetCreate(renderer, width, height, intern)) {
            _renderTargetDestroy(intern);
            delete intern;
            return;
        }

        m_internal = intern;
    }

    RenderTarget::~RenderTarget() {
        if (!m_internal)
            return;

        _renderTargetDestroy(m_internal);

        delete m_internal;
    }

    RenderTarget::RenderTarget(RenderTarget&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    RenderTarget& RenderTarget::operator=(RenderTarget&& other) {
        if (this == &other)
            return *this;

        if (m_internal) {
            _renderTargetDestroy(m_internal);
            delete m_internal;
        }

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool RenderTarget::valid() const {
        return (m_internal != nullptr &&
                m_internal->renderTarget != nullptr &&
                m_internal->colorTexture != nullptr &&
                m_internal->colorTexture->valid());
    }

    const Texture* RenderTarget::textureColorGet() const {
        RYO_ENSURE(valid(), nullptr, "Invalid render target");
        return m_internal->colorTexture;
    }

    const Texture* RenderTarget::textureDepthGet() const {
        return nullptr; // to be removed on all platforms i think
    } 
}
#include "../private.h"

namespace ryo {
    RenderTarget::RenderTarget(const Renderer& renderer, unsigned int width, unsigned int height) {
        RYO_ENSURE_VOID(renderer.valid(), "Invalid renderer");

        id<MTLDevice> device = renderer.m_internal->device;

        id<MTLTexture> colorTexture = _renderTargetCreateColorTexture(device, width, height);
        id<MTLTexture> depthTexture = _renderTargetCreateDepthTexture(device, width, height);

        InternalTexture* colorTextureIntern = new InternalTexture;
        colorTextureIntern->texture = colorTexture;
        Texture* colorTextureObject = new Texture(colorTextureIntern);

        InternalTexture* depthTextureIntern = new InternalTexture;
        depthTextureIntern->texture = depthTexture;
        Texture* depthTextureObject = new Texture(depthTextureIntern);

        InternalRenderTarget* intern = new InternalRenderTarget;
        intern->colorTexture = colorTextureObject;
        intern->depthTexture = depthTextureObject;
        intern->width = width;
        intern->height = height;

        m_internal = intern;
    }

    RenderTarget::~RenderTarget() {
        if (!m_internal)
            return;
        
        if (m_internal->colorTexture)
            delete m_internal->colorTexture;
        
        if (m_internal->depthTexture)
            delete m_internal->depthTexture;
        
        delete m_internal;
    }

    RenderTarget::RenderTarget(RenderTarget&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    RenderTarget& RenderTarget::operator=(RenderTarget&& other) {
        if (this == &other)
            return *this;
        
        if (m_internal) {
            if (m_internal->colorTexture)
                delete m_internal->colorTexture;
            
            if (m_internal->depthTexture)
                delete m_internal->depthTexture;
            
            delete m_internal;
        }

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool RenderTarget::valid() const {
        return m_internal != nullptr && m_internal->colorTexture != nullptr && m_internal->colorTexture->valid() && m_internal->depthTexture != nullptr && m_internal->depthTexture->valid();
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

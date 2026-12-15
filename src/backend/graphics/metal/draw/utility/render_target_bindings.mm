#include "../private.h"

namespace ryo {
    id<MTLTexture> _drawGetColorTexture(InternalRenderer& ir, RenderTarget* target) {
        // what the fuck happened here
        if (target != nullptr) {
            if (target->m_internal != nullptr) {
                if (target->m_internal->colorTexture != nullptr) {
                    if (target->m_internal->colorTexture->m_internal != nullptr) {
                        if (target->m_internal->colorTexture->m_internal->texture != nil) {
                            return target->m_internal->colorTexture->m_internal->texture;
                        }
                    }
                }
            }
        }

        return ir.currentDrawable.texture;
    }

    id<MTLTexture> _drawGetDepthTexture(InternalRenderer& ir, RenderTarget* target) {
        if (target != nullptr) {
            if (target->m_internal != nullptr) {
                if (target->m_internal->depthTexture != nullptr) {
                    if (target->m_internal->depthTexture->m_internal != nullptr) {
                        if (target->m_internal->depthTexture->m_internal->texture != nil) {
                            return target->m_internal->depthTexture->m_internal->texture;
                        }
                    }
                }
            }
        }

        return ir.mainWindowDepthTexture;
    }
}
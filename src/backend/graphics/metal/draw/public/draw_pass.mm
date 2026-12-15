#include "../private.h"

namespace ryo {
    void Renderer::drawPassBegin(RenderTarget* target, const Color* clearColor) {
        RYO_ENSURE_VOID(valid(), "Invalid renderer");
        RYO_ENSURE_VOID(m_internal->inFrame, "Renderer not in a frame");
        RYO_ENSURE_VOID(!m_internal->inPass, "Renderer already in a pass");

        MTLRenderPassDescriptor* pass = [MTLRenderPassDescriptor renderPassDescriptor];
        pass.colorAttachments[0].texture = _drawGetColorTexture(*m_internal, target);
        pass.colorAttachments[0].storeAction = MTLStoreActionStore;
        pass.depthAttachment.texture = _drawGetDepthTexture(*m_internal, target);
        pass.depthAttachment.storeAction = MTLStoreActionStore;
        pass.stencilAttachment.texture = _drawGetDepthTexture(*m_internal, target);
        pass.stencilAttachment.storeAction = MTLStoreActionStore;

        if (clearColor != nullptr) {
            pass.colorAttachments[0].loadAction = MTLLoadActionClear;
            pass.colorAttachments[0].clearColor = MTLClearColorMake(clearColor->r, clearColor->g, clearColor->b, clearColor->a);
            pass.depthAttachment.loadAction = MTLLoadActionClear;
            pass.depthAttachment.clearDepth = 1.0f;
            pass.stencilAttachment.loadAction = MTLLoadActionClear;
            pass.stencilAttachment.clearStencil = 0;
        } else {
            pass.colorAttachments[0].loadAction = MTLLoadActionLoad;
            pass.depthAttachment.loadAction = MTLLoadActionLoad;
            pass.stencilAttachment.loadAction = MTLLoadActionLoad;
        }

        m_internal->currentEncoder = [m_internal->currentCommandBuffer renderCommandEncoderWithDescriptor:pass];
        m_internal->currentTarget = target;
        m_internal->inPass = true;
    }

    void Renderer::drawPassEnd() {
        RYO_ENSURE_VOID(valid(), "Invalid renderer handle");
        RYO_ENSURE_VOID(m_internal->inFrame, "Renderer not in a frame");
        RYO_ENSURE_VOID(m_internal->inPass, "Renderer not in a pass");

        [m_internal->currentEncoder endEncoding];
        m_internal->currentEncoder = nil;
        m_internal->currentTarget = nullptr;
        m_internal->inPass = false;
    }
}
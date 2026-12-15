#include "../../private.h"

namespace ryo {
    void Renderer::frameBegin() {
        RYO_ENSURE_VOID(valid(), "Invalid renderer");
        RYO_ENSURE_VOID(!m_internal->inFrame, "Renderer already in a frame");

        // the platform can resize the window at any time so a resize event may come
        // before or after it actually laid the view out, so the drawable is synced
        // with the view's bounds instead of relying on resize() timing
        _rendererSyncLayerSize(*m_internal);

        if (m_internal->autoreleasePool) {
            [m_internal->autoreleasePool drain];
            m_internal->autoreleasePool = nil;
        }

        m_internal->autoreleasePool = [[NSAutoreleasePool alloc] init];
        m_internal->currentCommandBuffer = [m_internal->queue commandBuffer];
        m_internal->currentDrawable = [m_internal->metalLayer nextDrawable];

        if (!m_internal->currentCommandBuffer || !m_internal->currentDrawable) {
            m_internal->currentCommandBuffer = nil;
            m_internal->currentDrawable = nil;
        }

        m_internal->inFrame = true;
    }

    bool Renderer::frameEnd() {
        RYO_ENSURE(valid(), false, "Invalid renderer");
        RYO_ENSURE(m_internal->inFrame, false, "Renderer is not in a frame");

        if (m_internal->currentCommandBuffer && m_internal->currentDrawable) {
            [m_internal->currentCommandBuffer presentDrawable:m_internal->currentDrawable];
            [m_internal->currentCommandBuffer commit];
        }
        
        m_internal->currentCommandBuffer = nil;
        m_internal->currentDrawable = nil;

        if (m_internal->autoreleasePool) {
            [m_internal->autoreleasePool drain];
            m_internal->autoreleasePool = nil;
        }

        m_internal->inFrame = false;

        return true;
    }
}

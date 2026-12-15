#include "../../private.h"

#include <psp2/gxm.h>

namespace ryo {
    void Renderer::frameBegin() {
        RYO_ENSURE_VOID(valid(), "Invalid renderer");
        RYO_ENSURE_VOID(!m_internal->inFrame, "Renderer already in a frame");

        _DisplayBuffer& buffer = m_internal->displayBuffers[m_internal->backBuffer];
        sceGxmPadHeartbeat(&buffer.surface, buffer.sync);

        m_internal->inFrame = true;
    }

    bool Renderer::frameEnd() {
        RYO_ENSURE(valid(), false, "Invalid renderer");
        RYO_ENSURE(m_internal->inFrame, false, "Renderer is not in a frame");

        _DisplayBuffer& front = m_internal->displayBuffers[m_internal->frontBuffer];
        _DisplayBuffer& back = m_internal->displayBuffers[m_internal->backBuffer];

        if (sceGxmDisplayQueueAddEntry(front.sync, back.sync, &back.data) < 0) {
            errorSet("Failed to add display queue entry");
            return false;
        }

        m_internal->frontBuffer = m_internal->backBuffer;
        m_internal->backBuffer = (m_internal->backBuffer + 1) % 3;

        m_internal->inFrame = false;

        return true;
    }
}

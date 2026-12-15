#include "../../private.h"

namespace ryo {
    void Renderer::frameBegin() {
        // optional safety flags like ir.m_inFrame can be added here
        // in d3d11, immediate commands execute directly so frameBegin is not needed as much

        RYO_ENSURE_VOID(valid(), "Invalid renderer");
        RYO_ENSURE_VOID(!m_internal->inFrame, "Renderer is in a frame already");

        m_internal->inFrame = true;
    }

    bool Renderer::frameEnd() {
        RYO_ENSURE(valid(), false, "Invalid renderer");
        RYO_ENSURE(m_internal->inFrame, false, "Renderer is not in a frame");
        RYO_ASSERT(m_internal->swapChain, false, "Renderer has no swapchain");

        HRESULT hr = m_internal->swapChain->Present(m_internal->vsync ? 1 : 0, 0);
        if (FAILED(hr)) {
            errorSet("Swapchain present failed HRESULT: 0x%08X", static_cast<unsigned int>(hr));
            return false;
        }

        m_internal->inFrame = false;

        return true;
    }
}

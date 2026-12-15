#include "../private.h"

namespace ryo {
    void Renderer::drawPassBegin(RenderTarget* renderTarget, const Color* clearColor) {
        RYO_ENSURE_VOID(valid(), "Invalid renderer");
        RYO_ENSURE_VOID(m_internal->inFrame, "Renderer not in a frame");
        RYO_ENSURE_VOID(!m_internal->inPass, "Renderer is already in a draw pass");

        SceGxmRenderTarget* gxmTarget = nullptr;
        SceGxmColorSurface* colorSurface = nullptr;
        SceGxmDepthStencilSurface* depthSurface = nullptr;
        SceGxmSyncObject* sync = nullptr;
        float width = 0.0f;
        float height = 0.0f;

        if (renderTarget != nullptr && renderTarget->valid()) {
            gxmTarget = renderTarget->m_internal->renderTarget;
            colorSurface = &renderTarget->m_internal->colorSurface;
            depthSurface = &renderTarget->m_internal->depthSurface;
            sync = renderTarget->m_internal->sync;
            width = static_cast<float>(renderTarget->m_internal->width);
            height = static_cast<float>(renderTarget->m_internal->height);
            m_internal->currentTarget = renderTarget;
        } else {
            _DisplayBuffer& buffer = m_internal->displayBuffers[m_internal->backBuffer];
            gxmTarget = m_internal->renderTarget;
            colorSurface = &buffer.surface;
            depthSurface = &m_internal->depthSurface;
            sync = buffer.sync;
            width = static_cast<float>(m_internal->width);
            height = static_cast<float>(m_internal->height);
            m_internal->currentTarget = nullptr;
        }

        int result = sceGxmBeginScene(
            m_internal->context,
            0,
            gxmTarget,
            nullptr,
            nullptr,
            sync,
            colorSurface,
            depthSurface
        );
        if (result < 0) {
            errorSet("sceGxmBeginScene failed: 0x%08X", result);
            return; // TODO: make this function return a bool
        }

        float xOffset = width * 0.5f;
        float yOffset = height * 0.5f;
        float widthScale = width * 0.5f;
        float heightScale = -height * 0.5f;

        sceGxmSetViewport(m_internal->context, xOffset, widthScale, yOffset, heightScale, 0.0f, 1.0f);

        m_internal->inPass = true;

        if (clearColor != nullptr) {
            DrawSettings clearSettings = {};
            clearSettings.cullMode = CULL_MODE_NONE;
            clearSettings.camera = nullptr;

            Matrix4 clearTransform = Matrix4::translation(0.0f, 0.0f, 1.0f) * Matrix4::scaling(2.0f, 2.0f, 1.0f);

            drawRectColor(*clearColor, clearTransform, &clearSettings);
        }
    }

    void Renderer::drawPassEnd() {
        RYO_ENSURE_VOID(valid(), "Invalid renderer");
        RYO_ENSURE_VOID(m_internal->inFrame, "Renderer not in a frame");
        RYO_ENSURE_VOID(m_internal->inPass, "Renderer is not in a draw pass");

        sceGxmEndScene(m_internal->context, nullptr, nullptr);
        m_internal->currentTarget = nullptr;
        m_internal->inPass = false;
    }
}
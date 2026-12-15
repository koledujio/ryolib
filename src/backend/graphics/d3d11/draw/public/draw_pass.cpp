#include "../private.h"

namespace ryo {
    void Renderer::drawPassBegin(RenderTarget* target, const Color* clearColor) {
        RYO_ENSURE_VOID(valid(), "Invalid renderer");
        RYO_ENSURE_VOID(m_internal->inFrame, "Renderer not in a frame");
        RYO_ENSURE_VOID(!m_internal->inPass, "Renderer already in a draw pass");

        ID3D11RenderTargetView* colorView = nullptr;
        ID3D11DepthStencilView* depthView = nullptr;

        if (target) {
            RYO_ENSURE_VOID(target->valid(), "Invalid render target");

            colorView = target->m_internal->colorView;
            depthView = target->m_internal->depthView;
        } else {
            colorView = m_internal->colorView;
            depthView = m_internal->depthView;
        }

        RYO_ASSERT_VOID(colorView != nullptr, "Invalid render target view");
        RYO_ASSERT_VOID(depthView != nullptr, "Invalid depth stencil view");

        m_internal->context->OMSetRenderTargets(1, &colorView, depthView);
        m_internal->context->OMSetDepthStencilState(m_internal->depthStates[0], 0);

        int width = target ? target->m_internal->width : m_internal->width;
        int height = target ? target->m_internal->height : m_internal->height;

        D3D11_VIEWPORT viewport = {};
        viewport.TopLeftX = 0.0f;
        viewport.TopLeftY = 0.0f;
        viewport.Width = static_cast<float>(width);
        viewport.Height = static_cast<float>(height);
        viewport.MinDepth = 0.0f;
        viewport.MaxDepth = 1.0f;

        m_internal->context->RSSetViewports(1, &viewport);

        if (clearColor) {
            const float color[] = {
                clearColor->r,
                clearColor->g,
                clearColor->b,
                clearColor->a
            };

            m_internal->context->ClearRenderTargetView(colorView, color);

            if (depthView) {
                m_internal->context->ClearDepthStencilView(depthView, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
            }
        }

        m_internal->currentTarget = target;
        m_internal->inPass = true;
    }

    void Renderer::drawPassEnd() {
        RYO_ENSURE_VOID(valid(), "Invalid renderer");
        RYO_ENSURE_VOID(m_internal->inFrame, "Renderer not in a frame");
        RYO_ENSURE_VOID(m_internal->inPass, "Renderer not in a draw pass");

        m_internal->context->OMSetRenderTargets(0, nullptr, nullptr);

        m_internal->currentTarget = nullptr;
        m_internal->inPass = false;
    }
}

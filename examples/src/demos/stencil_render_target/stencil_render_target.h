#pragma once

#include "../../demo.h"
#include <cmath>

class StencilRenderTargetDemo : public Demo {
public:
    const char* titleGet() const override {
        return "Stencil Render Target";
    }

    bool init(DemoContext& ctx) override {
        m_camera.projectionType = ryo::CAMERA_PROJECTION_TYPE_ORTHOGRAPHIC;
        m_camera.orthographicSize = 720.0f;
        m_camera.nearPlane = -1.0f;
        m_camera.farPlane = 1.0f;
        m_camera.position = {0.0f, 0.0f, 1.0f};
        m_camera.target = {0.0f, 0.0f, 0.0f};
        m_camera.up = {0.0f, 1.0f, 0.0f};

        m_settings.cullMode = ryo::CULL_MODE_BACK;
        m_settings.windingOrder = ryo::WINDING_ORDER_COUNTER_CLOCKWISE;
        m_settings.fillMode = ryo::FILL_MODE_SOLID;
        m_settings.depthMode = ryo::DEPTH_MODE_DISABLED;
        m_settings.camera = &m_camera;
        m_settings.pipelineOverride = nullptr;
        m_settings.stencil = nullptr;

        m_texture = ryo::imageLoadTexture(ctx.renderer, "assets/hatsune-miku.png", m_width, m_height);
        if (m_texture == nullptr || !m_texture->valid()) {
            printf("Failed to load image: %s\n", ryo::errorGet());
            quit(ctx);
            return false;
        }

        float renderTargetWidth = (float)m_width / (float)m_height * 720.0f;
        float renderTargetHeight = 720.0f;

        m_renderTarget = new ryo::RenderTarget(ctx.renderer, renderTargetWidth, renderTargetHeight);
        if (!m_renderTarget->valid()) {
            printf("Failed to create render target: %s\n", ryo::errorGet());
            quit(ctx);
            return false;
        }

        m_stencil = new ryo::Stencil(ctx.renderer);
        if (!m_stencil->valid()) {
            printf("Failed to create stencil: %s\n", ryo::errorGet());
            quit(ctx);
            return false;
        }

        ryo::Matrix4 stencilMatrix = ryo::Matrix4::scaling(450.0f, 450.0f, 1.0f);

        m_renderTargetCamera.projectionType = ryo::CAMERA_PROJECTION_TYPE_ORTHOGRAPHIC;
        m_renderTargetCamera.orthographicSize = 720.0f;
        m_renderTargetCamera.nearPlane = -1.0f;
        m_renderTargetCamera.farPlane = 1.0f;
        m_renderTargetCamera.position = {0.0f, 0.0f, 1.0f};
        m_renderTargetCamera.target = {0.0f, 0.0f, 0.0f};
        m_renderTargetCamera.up = {0.0f, 1.0f, 0.0f};

        m_stencil->drawRectangle(stencilMatrix, &m_renderTargetCamera);

        m_renderTargetSettings.cullMode = ryo::CULL_MODE_BACK;
        m_renderTargetSettings.windingOrder = ryo::WINDING_ORDER_COUNTER_CLOCKWISE;
        m_renderTargetSettings.fillMode = ryo::FILL_MODE_SOLID;
        m_renderTargetSettings.depthMode = ryo::DEPTH_MODE_DISABLED;
        m_renderTargetSettings.camera = &m_renderTargetCamera;
        m_renderTargetSettings.pipelineOverride = nullptr;
        m_renderTargetSettings.stencil = m_stencil;

        m_imageDrawn = false;

        m_matrix = ryo::Matrix4::scaling(renderTargetWidth, renderTargetHeight, 1.0f);

        return true;
    }

    void quit(DemoContext& ctx) override {
        if (m_renderTarget != nullptr) {
            delete m_renderTarget;
            m_renderTarget = nullptr;
        }

        if (m_texture != nullptr) {
            delete m_texture;
            m_texture = nullptr;
        }

        if (m_stencil != nullptr) {
            delete m_stencil;
            m_stencil = nullptr;
        }
    }

    void render(DemoContext& ctx) override {
        ryo::Color clearColor = {0.0f, 0.0f, 0.0f, 1.0f};
        ryo::Color imageColor = {1.0f, 1.0f, 1.0f, 1.0f};

        ryo::Matrix4 identity = ryo::Matrix4();

        if (!m_imageDrawn) {
            ctx.renderer.drawPassBegin(m_renderTarget, &clearColor);
            ctx.renderer.drawRectTexture(*m_texture, ryo::SAMPLER_TYPE_LINEAR, imageColor, m_matrix, &m_renderTargetSettings);
            ctx.renderer.drawPassEnd();

            m_imageDrawn = true;
        }

        ctx.renderer.drawPassBegin(nullptr, &clearColor);

        ctx.renderer.drawRectTexture(*m_renderTarget->textureColorGet(), ryo::SAMPLER_TYPE_LINEAR, imageColor, m_matrix, &m_settings);

        ctx.renderer.drawPassEnd();
    }

private:
    ryo::Camera m_camera;
    ryo::DrawSettings m_settings;
    ryo::Camera m_renderTargetCamera;
    ryo::DrawSettings m_renderTargetSettings;
    int m_width = 0;
    int m_height = 0;
    ryo::Texture* m_texture;
    ryo::RenderTarget* m_renderTarget = nullptr;
    bool m_imageDrawn = false;
    ryo::Stencil* m_stencil = nullptr;
    ryo::Matrix4 m_matrix;
};

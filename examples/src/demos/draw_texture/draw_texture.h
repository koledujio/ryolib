#pragma once

#include "../../demo.h"
#include <cmath>

class DrawTextureDemo : public Demo {
public:
    const char* titleGet() const override {
        return "Draw Texture";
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

        uint8_t checkerboardPixels[16] = {
            255, 0, 255, 255,
            0, 0, 0, 255,
            0, 0, 0, 255,
            255, 0, 255, 255
        };  
        
        m_width = 2;
        m_height = 2;

        ryo::TextureDesc desc{static_cast<unsigned int>(m_width), static_cast<unsigned int>(m_height), ryo::TEXTURE_PIXEL_FORMAT_RGBA8_UNORM, checkerboardPixels};
        m_texture = new ryo::Texture(ctx.renderer, desc);
        if (!m_texture->valid()) {
            printf("Failed to load texture: %s\n", ryo::errorGet());
            return false;
        }

        m_matrix = ryo::Matrix4::scaling((float)m_width / (float)m_height * 720.0f, 720.0f, 1.0f);

        return true;
    }

    void quit(DemoContext& ctx) override {
        if (m_texture != nullptr) {
            delete m_texture;
            m_texture = nullptr;
        }
    }

    void render(DemoContext& ctx) override {
        ryo::Color clearColor = {0.0f, 0.0f, 0.0f, 1.0f};
        ryo::Color textureColor = {1.0f, 1.0f, 1.0f, 1.0f};

        ctx.renderer.drawPassBegin(nullptr, &clearColor);

        ctx.renderer.drawRectTexture(*m_texture, ryo::SAMPLER_TYPE_NEAREST, textureColor, m_matrix, &m_settings);

        ctx.renderer.drawPassEnd();
    }

private:
    ryo::Camera m_camera;
    ryo::DrawSettings m_settings;
    ryo::Matrix4 m_matrix;
    int m_width = 0;
    int m_height = 0;
    ryo::Texture* m_texture;
};

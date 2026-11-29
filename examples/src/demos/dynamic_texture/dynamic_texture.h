#pragma once

#include "../../demo.h"

#include <cstdint>
#include <vector>

class DynamicTextureDemo : public Demo {
public:
    const char* title_get() const override {
        return "Dynamic Texture";
    }

    bool init(DemoContext& ctx) override {
        m_camera.projectionType = ryo::CAMERA_PROJECTION_TYPE_ORTHOGRAPHIC;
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

        m_framebuffer.assign(FRAME_WIDTH * FRAME_HEIGHT * 4, 0);
        render_framebuffer();

        ryo::TextureDesc desc{};
        desc.width = FRAME_WIDTH;
        desc.height = FRAME_HEIGHT;
        desc.format = ryo::TEXTURE_PIXEL_FORMAT_RGBA8_UNORM;
        desc.initialPixels = m_framebuffer.data();
        desc.bytesPerRow = 0;
        desc.updatable = true;

        m_texture = new ryo::Texture(ctx.renderer, desc);
        if (!m_texture->valid()) {
            printf("Failed to create dynamic texture: %s\n", ryo::error_get());
            delete m_texture;
            m_texture = nullptr;
            return false;
        }

        layout_update(ctx);
        return true;
    }

    void on_event(DemoContext& ctx, const ryo::Event& event) override {
        if (event.type == ryo::EVENT_WINDOW_RESIZED)
            layout_update(ctx);
    }

    void quit(DemoContext& ctx) override {
        (void)ctx;

        delete m_texture;
        m_texture = nullptr;
    }

    void update(DemoContext& ctx, float dt) override {
        (void)ctx;

        m_scroll += dt * 90.0f;
        render_framebuffer();
        if (!m_updateErrorReported && !m_texture->update(m_framebuffer.data(), 0)) {
            printf("Dynamic texture update failed: %s\n", ryo::error_get());
            m_updateErrorReported = true;
        }
    }

    void render(DemoContext& ctx) override {
        const ryo::Color clearColor = {0.0f, 0.0f, 0.0f, 1.0f};
        const ryo::Color textureColor = {1.0f, 1.0f, 1.0f, 1.0f};

        ctx.renderer.draw_pass_begin(nullptr, &clearColor);
        ctx.renderer.draw_rect_texture(*m_texture, ryo::SAMPLER_TYPE_NEAREST, textureColor, m_matrix, &m_settings);
        ctx.renderer.draw_pass_end();
    }

private:
    static constexpr unsigned int FRAME_WIDTH = 256;
    static constexpr unsigned int FRAME_HEIGHT = 240;
    static constexpr float FRAME_ASPECT = static_cast<float>(FRAME_WIDTH) / FRAME_HEIGHT;

    void layout_update(DemoContext& ctx) {
        if (ctx.screenHeight == 0 || ctx.screenWidth == 0)
            return;

        m_camera.orthographicSize = static_cast<float>(ctx.screenHeight);

        float width = 720.0f * FRAME_ASPECT;
        float height = 720.0f;
        const float screenAspect = static_cast<float>(ctx.screenWidth) / ctx.screenHeight;
        if (screenAspect < FRAME_ASPECT) {
            width = height * screenAspect;
            height = width / FRAME_ASPECT;
        }

        m_matrix = ryo::Matrix4::scaling(width, height, 1.0f);
    }

    static void rainbow_color(uint32_t hue, uint8_t rgb[3]) {
        hue &= 0xff;
        const uint32_t region = hue / 43;
        const uint32_t value = (hue % 43) * 255u / 43u;
        switch (region) {
        case 0: rgb[0] = 255; rgb[1] = static_cast<uint8_t>(value); rgb[2] = 0; break;
        case 1: rgb[0] = static_cast<uint8_t>(255 - value); rgb[1] = 255; rgb[2] = 0; break;
        case 2: rgb[0] = 0; rgb[1] = 255; rgb[2] = static_cast<uint8_t>(value); break;
        case 3: rgb[0] = 0; rgb[1] = static_cast<uint8_t>(255 - value); rgb[2] = 255; break;
        case 4: rgb[0] = static_cast<uint8_t>(value); rgb[1] = 0; rgb[2] = 255; break;
        default: rgb[0] = 255; rgb[1] = 0; rgb[2] = static_cast<uint8_t>(255 - value); break;
        }
    }

    void render_framebuffer() {
        const uint32_t scroll = static_cast<uint32_t>(m_scroll) % FRAME_HEIGHT;
        for (unsigned int y = 0; y < FRAME_HEIGHT; ++y) {
            const uint32_t sourceY = (y + FRAME_HEIGHT - scroll) % FRAME_HEIGHT;
            uint8_t rgb[3];
            rainbow_color(sourceY * 256u / FRAME_HEIGHT, rgb);

            uint8_t* row = m_framebuffer.data() + y * FRAME_WIDTH * 4;
            for (unsigned int x = 0; x < FRAME_WIDTH; ++x) {
                row[x * 4 + 0] = rgb[0];
                row[x * 4 + 1] = rgb[1];
                row[x * 4 + 2] = rgb[2];
                row[x * 4 + 3] = 255;
            }
        }
    }

    ryo::Texture* m_texture = nullptr;
    std::vector<uint8_t> m_framebuffer;
    ryo::Camera m_camera;
    ryo::DrawSettings m_settings;
    ryo::Matrix4 m_matrix;
    float m_scroll = 0.0f;
    bool m_updateErrorReported = false;
};

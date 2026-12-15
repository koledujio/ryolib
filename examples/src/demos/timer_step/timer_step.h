#pragma once

#include "../../demo.h"

class TimerFixedStepDemo : public Demo {
public:
    TimerFixedStepDemo() : m_timer60(60.0), m_timer10(10.0) {}

    const char* titleGet() const override {
        return "Timer Custom Step Rates";
    }

    bool init(DemoContext& ctx) override {
        m_camera.projectionType = ryo::CAMERA_PROJECTION_TYPE_ORTHOGRAPHIC;
        m_camera.orthographicSize = static_cast<float>(ctx.screenHeight);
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

        if (!labelCreate(ctx, "Top: 60 steps/s", m_topLabel) ||
            !labelCreate(ctx, "Bottom: 10 steps/s", bottomLabel)) {
            quit(ctx);
            return false;
        }

        return true;
    }

    void quit(DemoContext& ctx) override {
        (void)ctx;

        if (m_topLabel.texture) {
            delete m_topLabel.texture;
            m_topLabel.texture = nullptr;
        }
        if (bottomLabel.texture) {
            delete bottomLabel.texture;
            bottomLabel.texture = nullptr;
        }
    }

    void update(DemoContext& ctx, float dt) override {
        (void)ctx;
        (void)dt;

        m_timer60.tick();
        m_timer10.tick();

        const float step_60 = static_cast<float>(1.0 / m_timer60.stepRateGet());
        const float step_10 = static_cast<float>(1.0 / m_timer10.stepRateGet());
        const float limit = static_cast<float>(ctx.screenWidth) * 0.5f - 100.0f;

        const unsigned int steps_60 = m_timer60.stepsTake();
        move(m_topX, m_topVelocity, step_60 * steps_60, limit);

        const unsigned int steps_10 = m_timer10.stepsTake();
        move(bottomX, bottomVelocity, step_10 * steps_10, limit);
    }

    void render(DemoContext& ctx) override {
        const ryo::Color clearColor = {0.0f, 0.0f, 0.0f, 1.0f};
        const ryo::Color topColor = {1.0f, 0.2f, 0.2f, 1.0f};
        const ryo::Color bottomColor = {0.2f, 0.2f, 1.0f, 1.0f};
        const ryo::Color white = {1.0f, 1.0f, 1.0f, 1.0f};

        const float screenWidth = static_cast<float>(ctx.screenWidth);
        const float screenHeight = static_cast<float>(ctx.screenHeight);
        const float squareSize = 96.0f;
        const float topY = screenHeight * 0.18f;
        const float bottomY = -screenHeight * 0.18f;

        float contentScale = 1.0f;
        ctx.renderer.contentScaleGet(contentScale);
        const float textScale = contentScale > 0.0f ? 1.0f / contentScale : 1.0f;

        ryo::DrawSettings textSettings = ctx.baseDrawSettings;
        textSettings.pipelineOverride = &ctx.textPipeline;

        ctx.renderer.drawPassBegin(nullptr, &clearColor);

        drawSquare(ctx, topColor, m_topX, topY, squareSize);
        drawSquare(ctx, bottomColor, bottomX, bottomY, squareSize);

        drawLabel(ctx, textSettings, white, m_topLabel, topY + squareSize, textScale);
        drawLabel(ctx, textSettings, white, bottomLabel, bottomY + squareSize, textScale);

        ctx.renderer.drawPassEnd();
    }

private:
    struct Label {
        ryo::Texture* texture = nullptr;
        int m_width = 0;
        int m_height = 0;
    };

    bool labelCreate(DemoContext& ctx, const char* text, Label& label) {
        void* pixels = nullptr;
        if (!ctx.font.pixelsRenderLine(text, ryo::Color{1.0f, 1.0f, 1.0f, 1.0f}, label.m_width, label.m_height, pixels)) {
            printf("Failed to render fixed step label: %s\n", ryo::errorGet());
            return false;
        }

        ryo::TextureDesc desc{
            static_cast<unsigned int>(label.m_width),
            static_cast<unsigned int>(label.m_height),
            ryo::TEXTURE_PIXEL_FORMAT_RGBA8_UNORM,
            pixels
        };
        label.texture = new ryo::Texture(ctx.renderer, desc);
        ctx.font.pixelsFree(pixels);

        if (!label.texture->valid()) {
            printf("Failed to create fixed step label texture: %s\n", ryo::errorGet());
            return false;
        }
        return true;
    }

    void drawSquare(DemoContext& ctx, const ryo::Color& color, float x, float y, float size) {
        const ryo::Matrix4 matrix =
            ryo::Matrix4::translation(x, y, 0.0f) *
            ryo::Matrix4::scaling(size, size, 1.0f);
        ctx.renderer.drawRectColor(color, matrix, &m_settings);
    }

    void drawLabel(
        DemoContext& ctx,
        const ryo::DrawSettings& settings,
        const ryo::Color& color,
        const Label& label,
        float y,
        float textScale
    ) {
        if (!label.texture)
            return;

        const float m_width = static_cast<float>(label.m_width) * textScale;
        const float m_height = static_cast<float>(label.m_height) * textScale;
        const float x = -static_cast<float>(ctx.screenWidth) * 0.5f + 80.0f + m_width * 0.5f;

        const ryo::Matrix4 matrix =
            ryo::Matrix4::translation(x, y, 0.0f) *
            ryo::Matrix4::scaling(m_width, m_height, 1.0f);
        ctx.renderer.drawRectTexture(*label.texture, ryo::SAMPLER_TYPE_LINEAR, color, matrix, &settings);
    }

    static void move(float& x, float& velocity, float amount, float limit) {
        x += velocity * amount;
        if (x > limit) {
            x = limit - (x - limit);
            velocity = -velocity;
        } else if (x < -limit) {
            x = -limit + (-limit - x);
            velocity = -velocity;
        }
    }

    ryo::Timer m_timer60;
    ryo::Timer m_timer10;
    ryo::Camera m_camera;
    ryo::DrawSettings m_settings;
    Label m_topLabel;
    Label bottomLabel;
    float m_topX = 0.0f;
    float bottomX = 0.0f;
    float m_topVelocity = 260.0f;
    float bottomVelocity = 260.0f;
    unsigned int m_stepParity = 0;
};

#pragma once

#include <ryolib/ryolib.h>

struct DemoContext {
    ryo::Window& window;
    ryo::Renderer& renderer;
    ryo::AudioEngine& audioEngine;
    ryo::Gamepad*& gamepad;
    unsigned int screenWidth;
    unsigned int screenHeight;
    const ryo::DrawSettings& baseDrawSettings;
    const ryo::Pipeline& textPipeline;
    ryo::Font& font;
};

class Demo {
public:
    virtual ~Demo() = default;

    virtual const char* titleGet() const = 0;
    virtual bool init(DemoContext& ctx) { return true; }
    virtual void onEvent(DemoContext& ctx, const ryo::Event& event) {}
    virtual void update(DemoContext& ctx, float dt) {}
    virtual void render(DemoContext& ctx) = 0;
    virtual void quit(DemoContext& ctx) {}
};

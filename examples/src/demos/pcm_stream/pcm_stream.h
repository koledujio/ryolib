#pragma once

#include "../../demo.h"

#include <cstdio>

class PcmStreamDemo : public Demo {
public:
    const char* title_get() const override {
        return "PCM Stream";
    }

    bool init(DemoContext& ctx) override {
        ryo::PipelineDesc pipelineDesc = {};
        pipelineDesc.shader = ryo::BUILTIN_SHADER_TEXTURE;
        pipelineDesc.blendMode = ryo::BLEND_MODE_ALPHA;
        pipelineDesc.vertexLayout = ryo::VERTEX_LAYOUT_POSITION_UV;

        m_pipeline = new ryo::Pipeline(ctx.renderer, pipelineDesc);
        if (!m_pipeline->valid()) {
            printf("Failed to create pipeline: %s\n", ryo::error_get());
            return false;
        }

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
        m_settings.pipelineOverride = m_pipeline;
        m_settings.stencil = nullptr;

        ryo::FontConfig fontConfig = {};
        fontConfig.path = "assets/lato-400-normal.ttf";
        fontConfig.fontSize = 30.0f;

        m_font = new ryo::Font(fontConfig);
        if (!m_font->valid()) {
            printf("Failed to load font: %s\n", ryo::error_get());
            quit(ctx);
            return false;
        }

        const char* text = "Press X or ENTER to play the PCM stream!";
        ryo::Color textColor = {1.0f, 1.0f, 1.0f, 1.0f};

        void* pixels = nullptr;
        if (!m_font->pixels_render_line(text, textColor, m_width, m_height, pixels)) {
            printf("Failed to render text line: %s\n", ryo::error_get());
            quit(ctx);
            return false;
        }

        ryo::TextureDesc desc{static_cast<unsigned int>(m_width), static_cast<unsigned int>(m_height), ryo::TEXTURE_PIXEL_FORMAT_RGBA8_UNORM, pixels};
        m_texture = new ryo::Texture(ctx.renderer, desc);
        m_font->pixels_free(pixels);
        if (!m_texture->valid()) {
            printf("Failed to create text texture: %s\n", ryo::error_get());
            quit(ctx);
            return false;
        }

        FILE* file = fopen("assets/mikudayo.pcm", "rb");
        if (!file) {
            printf("Failed to open assets/mikudayo.pcm\n");
            quit(ctx);
            return false;
        }

        if (fseek(file, 0, SEEK_END) != 0) {
            printf("Failed to seek assets/mikudayo.pcm\n");
            fclose(file);
            quit(ctx);
            return false;
        }

        long fileSize = ftell(file);
        if (fileSize <= 0 || fseek(file, 0, SEEK_SET) != 0) {
            printf("Failed to read assets/mikudayo.pcm\n");
            fclose(file);
            quit(ctx);
            return false;
        }

        m_pcmData = new uint8_t[static_cast<size_t>(fileSize)];
        if (fread(m_pcmData, 1, static_cast<size_t>(fileSize), file) != static_cast<size_t>(fileSize)) {
            printf("Failed to read assets/mikudayo.pcm\n");
            fclose(file);
            quit(ctx);
            return false;
        }

        fclose(file);
        m_pcmFrameCount = static_cast<uint32_t>(fileSize) / PCM_BYTES_PER_FRAME;

        ryo::AudioStreamDesc streamDesc = {};
        streamDesc.sampleRate = PCM_SAMPLE_RATE;
        streamDesc.channels = PCM_CHANNELS;
        streamDesc.format = ryo::AUDIO_FORMAT_S16;
        streamDesc.bufferFrames = PCM_STREAM_BUFFER_FRAMES;

        m_stream = new ryo::AudioStream(ctx.audioEngine, streamDesc);
        if (!m_stream->valid()) {
            printf("Failed to create audio stream: %s\n", ryo::error_get());
            quit(ctx);
            return false;
        }

        return true;
    }

    void on_event(DemoContext& ctx, const ryo::Event& event) override {
        if (event.type == ryo::EVENT_PAD_BUTTON_DOWN &&
            event.data.pad.button == ryo::PAD_BUTTON_DOWN) {
            start();
        } else if (event.type == ryo::EVENT_KEY_DOWN &&
                   event.data.key.code == ryo::KEY_RETURN) {
            start();
        }
    }

    void update(DemoContext& ctx, float dt) override {
        if (!m_playing || !m_stream)
            return;

        pump();
        if (m_nextFrame >= m_pcmFrameCount && m_stream->available_get() == 0)
            m_playing = false;
    }

    void quit(DemoContext& ctx) override {
        if (m_stream != nullptr) {
            delete m_stream;
            m_stream = nullptr;
        }

        if (m_pcmData != nullptr) {
            delete[] m_pcmData;
            m_pcmData = nullptr;
        }

        if (m_texture != nullptr) {
            delete m_texture;
            m_texture = nullptr;
        }

        if (m_pipeline != nullptr) {
            delete m_pipeline;
            m_pipeline = nullptr;
        }

        if (m_font != nullptr) {
            delete m_font;
            m_font = nullptr;
        }
    }

    void render(DemoContext& ctx) override {
        ryo::Color clearColor = {0.0f, 0.0f, 0.0f, 1.0f};
        ryo::Color imageColor = {1.0f, 1.0f, 1.0f, 1.0f};

        ryo::Matrix4 matrix = ryo::Matrix4::scaling((float)m_width, (float)m_height, 1.0f);

        ctx.renderer.draw_pass_begin(nullptr, &clearColor);

        ctx.renderer.draw_rect_texture(*m_texture, ryo::SAMPLER_TYPE_LINEAR, imageColor, matrix, &m_settings);

        ctx.renderer.draw_pass_end();
    }

private:
    static const uint32_t PCM_SAMPLE_RATE = 48000;
    static const uint16_t PCM_CHANNELS = 2;
    static const uint32_t PCM_BYTES_PER_SAMPLE = sizeof(int16_t);
    static const uint32_t PCM_BYTES_PER_FRAME = PCM_CHANNELS * PCM_BYTES_PER_SAMPLE;
    static const uint32_t PCM_STREAM_BUFFER_FRAMES = 8192;
    static const uint32_t PCM_STREAM_CHUNK_FRAMES = 2048;

    void start() {
        if (!m_stream || !m_stream->valid())
            return;

        m_nextFrame = 0;
        m_playing = true;

        m_stream->play();
        pump();
    }

    void pump() {
        if (!m_playing || !m_stream || m_nextFrame >= m_pcmFrameCount)
            return;

        if (m_stream->available_get() >= PCM_STREAM_BUFFER_FRAMES / 2)
            return;

        uint32_t framesToWrite = PCM_STREAM_CHUNK_FRAMES;
        uint32_t framesLeft = m_pcmFrameCount - m_nextFrame;
        if (framesToWrite > framesLeft)
            framesToWrite = framesLeft;

        const uint8_t* frames = m_pcmData + m_nextFrame * PCM_BYTES_PER_FRAME;
        uint32_t written = m_stream->write(frames, framesToWrite);
        m_nextFrame += written;
    }

    ryo::Pipeline* m_pipeline = nullptr;
    ryo::Camera m_camera;
    ryo::DrawSettings m_settings;
    ryo::Font* m_font = nullptr;
    int m_width = 0;
    int m_height = 0;
    ryo::Texture* m_texture = nullptr;
    ryo::AudioStream* m_stream = nullptr;

    uint8_t* m_pcmData = nullptr;
    uint32_t m_pcmFrameCount = 0;
    uint32_t m_nextFrame = 0;
    bool m_playing = false;
};

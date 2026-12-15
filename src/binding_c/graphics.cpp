#include "private.h"

#include <ryolib/graphics/graphics.h>
#include <ryolibc/graphics.h>

#include <vector>

namespace {
    ryo::Matrix4 toCpp(RyoMatrix4 matrix) {
        ryo::Matrix4 result;
        for (int i = 0; i < 16; ++i)
            result.m_m[i] = matrix.m[i];
        return result;
    }

    ryo::Color toCpp(RyoColor color) {
        return ryo::Color{color.r, color.g, color.b, color.a};
    }

    ryo::RendererConfig toCpp(RyoRendererConfig config) {
        ryo::RendererConfig result{};
        result.nativeWindowHandle = config.nativeWindowHandle;
        result.width = config.width;
        result.height = config.height;
        result.contentScale = config.contentScale;
        result.vsync = config.vsync != RYFALSE;
        return result;
    }

    ryo::TextureDesc toCpp(RyoTextureDesc desc) {
        ryo::TextureDesc result{};
        result.width = desc.width;
        result.height = desc.height;
        result.format = static_cast<ryo::TexturePixelFormat>(desc.format);
        result.initialPixels = desc.initialPixels;
        result.bytesPerRow = desc.bytesPerRow;
        result.updatable = desc.updatable != RYFALSE;
        return result;
    }

    ryo::Camera toCpp(const RyoCamera& camera) {
        ryo::Camera result{};
        result.position = ryo::Vector3{camera.position.x, camera.position.y, camera.position.z};
        result.target = ryo::Vector3{camera.target.x, camera.target.y, camera.target.z};
        result.up = ryo::Vector3{camera.up.x, camera.up.y, camera.up.z};
        result.projectionType = static_cast<ryo::CameraProjectionType>(camera.projectionType);
        result.fovY = camera.fovY;
        result.orthographicSize = camera.orthographicSize;
        result.nearPlane = camera.nearPlane;
        result.farPlane = camera.farPlane;
        return result;
    }

    ryo::DrawSettings toCpp(const RyoDrawSettings* settings, ryo::Camera& camera) {
        ryo::DrawSettings result{};
        if (!settings)
            return result;

        result.cullMode = static_cast<ryo::CullMode>(settings->cullMode);
        result.windingOrder = static_cast<ryo::WindingOrder>(settings->windingOrder);
        result.fillMode = static_cast<ryo::FillMode>(settings->fillMode);
        result.depthMode = static_cast<ryo::DepthMode>(settings->depthMode);

        if (settings->camera) {
            camera = toCpp(*settings->camera);
            result.camera = &camera;
        }

        result.pipelineOverride = reinterpret_cast<const ryo::Pipeline*>(settings->pipelineOverride);
        result.stencil = reinterpret_cast<const ryo::Stencil*>(settings->stencil);
        return result;
    }
}

extern "C" {
    RyoRenderer* ryo_renderer_create(RyoRendererConfig config) {
        RYO_C_TRY
        return reinterpret_cast<RyoRenderer*>(new ryo::Renderer(toCpp(config)));
        RYO_C_CATCH(nullptr)
    }

    RyoRenderer* ryo_renderer_create_shared(RyoRendererConfig config, const RyoRenderer* renderer) {
        RYO_C_REQUIRE(renderer, nullptr)

        RYO_C_TRY
        const ryo::Renderer& cppRenderer = *reinterpret_cast<const ryo::Renderer*>(renderer);
        return reinterpret_cast<RyoRenderer*>(new ryo::Renderer(toCpp(config), cppRenderer));
        RYO_C_CATCH(nullptr)
    }

    void ryo_renderer_destroy(RyoRenderer* renderer) {
        RYO_C_TRY
        delete reinterpret_cast<ryo::Renderer*>(renderer);
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_renderer_valid(const RyoRenderer* renderer) {
        RYO_C_REQUIRE(renderer, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<const ryo::Renderer*>(renderer)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_renderer_resize(RyoRenderer* renderer, unsigned int width, unsigned int height) {
        RYO_C_REQUIRE(renderer, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::Renderer*>(renderer)->resize(width, height) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_renderer_size_get(const RyoRenderer* renderer, unsigned int* outWidth, unsigned int* outHeight) {
        RYO_C_REQUIRE(renderer && outWidth && outHeight, RYFALSE)

        RYO_C_TRY
        unsigned int width = 0;
        unsigned int height = 0;
        if (!reinterpret_cast<const ryo::Renderer*>(renderer)->sizeGet(width, height))
            return RYFALSE;

        *outWidth = width;
        *outHeight = height;
        return RYTRUE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_renderer_content_scale_get(RyoRenderer* renderer, float* outScale) {
        RYO_C_REQUIRE(renderer && outScale, RYFALSE)

        RYO_C_TRY
        float scale = 0.0f;
        if (!reinterpret_cast<ryo::Renderer*>(renderer)->contentScaleGet(scale))
            return RYFALSE;

        *outScale = scale;
        return RYTRUE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_renderer_content_scale_set(RyoRenderer* renderer, float scale) {
        RYO_C_REQUIRE(renderer, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::Renderer*>(renderer)->contentScaleSet(scale) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_renderer_vsync_get(const RyoRenderer* renderer, RYBOOL* outEnabled) {
        RYO_C_REQUIRE(renderer && outEnabled, RYFALSE)

        RYO_C_TRY
        bool enabled = false;
        if (!reinterpret_cast<const ryo::Renderer*>(renderer)->vsyncGet(enabled))
            return RYFALSE;

        *outEnabled = enabled ? RYTRUE : RYFALSE;
        return RYTRUE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_renderer_vsync_set(RyoRenderer* renderer, RYBOOL enabled) {
        RYO_C_REQUIRE(renderer, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::Renderer*>(renderer)->vsyncSet(enabled != RYFALSE) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_renderer_frame_begin(RyoRenderer* renderer) {
        RYO_C_REQUIRE(renderer, RYFALSE)

        RYO_C_TRY
        reinterpret_cast<ryo::Renderer*>(renderer)->frameBegin();
        return RYTRUE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_renderer_frame_end(RyoRenderer* renderer) {
        RYO_C_REQUIRE(renderer, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::Renderer*>(renderer)->frameEnd() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RyoPipeline* ryo_renderer_pipeline_builtin_get(const RyoRenderer* renderer, RyoBuiltinPipeline builtinPipeline) {
        RYO_C_REQUIRE(renderer, nullptr)

        RYO_C_TRY
        const ryo::Pipeline& pipeline = reinterpret_cast<const ryo::Renderer*>(renderer)
            ->pipelineBuiltinGet(static_cast<ryo::BuiltinPipeline>(builtinPipeline));
        return reinterpret_cast<RyoPipeline*>(const_cast<ryo::Pipeline*>(&pipeline));
        RYO_C_CATCH(nullptr)
    }

    void ryo_renderer_draw_pass_begin(RyoRenderer* renderer, RyoRenderTarget* renderTarget, const RyoColor* clearColor) {
        RYO_C_REQUIRE_VOID(renderer)

        RYO_C_TRY
        ryo::RenderTarget* cppRenderTarget = reinterpret_cast<ryo::RenderTarget*>(renderTarget);
        ryo::Color color{};
        const ryo::Color* cppClearColor = nullptr;
        if (clearColor) {
            color = toCpp(*clearColor);
            cppClearColor = &color;
        }

        reinterpret_cast<ryo::Renderer*>(renderer)->drawPassBegin(cppRenderTarget, cppClearColor);
        RYO_C_CATCH_VOID
    }

    void ryo_renderer_draw_pass_end(RyoRenderer* renderer) {
        RYO_C_REQUIRE_VOID(renderer)

        RYO_C_TRY
        reinterpret_cast<ryo::Renderer*>(renderer)->drawPassEnd();
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_renderer_draw_ex(const RyoRenderer* renderer, const RyoDrawCall* draw) {
        RYO_C_REQUIRE(renderer && draw && draw->pipeline && draw->vertexBuffer && draw->indexBuffer, RYFALSE)
        RYO_C_REQUIRE(draw->textureCount == 0 || (draw->textures && draw->samplerTypes), RYFALSE)

        RYO_C_TRY
        std::vector<const ryo::Texture*> textures;
        std::vector<ryo::SamplerType> samplerTypes;
        textures.reserve(draw->textureCount);
        samplerTypes.reserve(draw->textureCount);

        for (uint32_t i = 0; i < draw->textureCount; ++i) {
            textures.push_back(reinterpret_cast<const ryo::Texture*>(draw->textures[i]));
            samplerTypes.push_back(static_cast<ryo::SamplerType>(draw->samplerTypes[i]));
        }

        ryo::DrawCall cppDraw{
            *reinterpret_cast<const ryo::Pipeline*>(draw->pipeline),
            *reinterpret_cast<const ryo::Buffer*>(draw->vertexBuffer),
            draw->vertexStride,
            *reinterpret_cast<const ryo::Buffer*>(draw->indexBuffer),
            draw->indexCount,
            textures.empty() ? nullptr : textures.data(),
            samplerTypes.empty() ? nullptr : samplerTypes.data(),
            draw->textureCount,
            draw->vertexUniformData,
            draw->vertexUniformDataSize,
            draw->fragmentUniformData,
            draw->fragmentUniformDataSize,
            static_cast<ryo::CullMode>(draw->cullMode),
            static_cast<ryo::WindingOrder>(draw->windingOrder),
            static_cast<ryo::FillMode>(draw->fillMode),
            static_cast<ryo::DepthMode>(draw->depthMode),
            reinterpret_cast<const ryo::Stencil*>(draw->stencil)
        };

        return reinterpret_cast<const ryo::Renderer*>(renderer)->drawEx(cppDraw) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_renderer_draw_rect_color(const RyoRenderer* renderer, RyoColor color, RyoMatrix4 matrix, const RyoDrawSettings* settings) {
        RYO_C_REQUIRE(renderer, RYFALSE)

        RYO_C_TRY
        ryo::Camera camera;
        ryo::DrawSettings cppSettings = toCpp(settings, camera);
        return reinterpret_cast<const ryo::Renderer*>(renderer)->drawRectColor(
            toCpp(color), toCpp(matrix), settings ? &cppSettings : nullptr
        ) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_renderer_draw_rect_texture(const RyoRenderer* renderer, const RyoTexture* texture, RyoSamplerType samplerType, RyoColor color, RyoMatrix4 matrix, const RyoDrawSettings* settings) {
        RYO_C_REQUIRE(renderer && texture, RYFALSE)

        RYO_C_TRY
        ryo::Camera camera;
        ryo::DrawSettings cppSettings = toCpp(settings, camera);
        return reinterpret_cast<const ryo::Renderer*>(renderer)->drawRectTexture(
            *reinterpret_cast<const ryo::Texture*>(texture),
            static_cast<ryo::SamplerType>(samplerType),
            toCpp(color),
            toCpp(matrix),
            settings ? &cppSettings : nullptr
        ) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_renderer_draw_mesh_texture(const RyoRenderer* renderer, const RyoBuffer* vertexBuffer, const RyoBuffer* indexBuffer, uint32_t indexCount, const RyoTexture* texture, RyoSamplerType samplerType, RyoColor color, RyoMatrix4 matrix, const RyoDrawSettings* settings) {
        RYO_C_REQUIRE(renderer && vertexBuffer && indexBuffer && texture, RYFALSE)

        RYO_C_TRY
        ryo::Camera camera;
        ryo::DrawSettings cppSettings = toCpp(settings, camera);
        return reinterpret_cast<const ryo::Renderer*>(renderer)->drawMeshTexture(
            *reinterpret_cast<const ryo::Buffer*>(vertexBuffer),
            *reinterpret_cast<const ryo::Buffer*>(indexBuffer),
            indexCount,
            *reinterpret_cast<const ryo::Texture*>(texture),
            static_cast<ryo::SamplerType>(samplerType),
            toCpp(color),
            toCpp(matrix),
            settings ? &cppSettings : nullptr
        ) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RyoTexture* ryo_texture_create(const RyoRenderer* renderer, RyoTextureDesc desc) {
        RYO_C_REQUIRE(renderer, nullptr)

        RYO_C_TRY
        const ryo::Renderer& cppRenderer = *reinterpret_cast<const ryo::Renderer*>(renderer);
        return reinterpret_cast<RyoTexture*>(new ryo::Texture(cppRenderer, toCpp(desc)));
        RYO_C_CATCH(nullptr)
    }

    void ryo_texture_destroy(RyoTexture* texture) {
        RYO_C_TRY
        delete reinterpret_cast<ryo::Texture*>(texture);
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_texture_valid(const RyoTexture* texture) {
        RYO_C_REQUIRE(texture, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<const ryo::Texture*>(texture)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_texture_update(RyoTexture* texture, const void* pixels, unsigned int bytesPerRow) {
        RYO_C_REQUIRE(texture, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::Texture*>(texture)->update(pixels, bytesPerRow) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_texture_update_region(RyoTexture* texture, unsigned int x, unsigned int y, unsigned int width, unsigned int height, const void* pixels, unsigned int bytesPerRow) {
        RYO_C_REQUIRE(texture, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::Texture*>(texture)->updateRegion(x, y, width, height, pixels, bytesPerRow) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RyoBuffer* ryo_buffer_create(const RyoRenderer* renderer, const void* data, size_t size, RyoBufferType type) {
        RYO_C_REQUIRE(renderer, nullptr)

        RYO_C_TRY
        const ryo::Renderer& cppRenderer = *reinterpret_cast<const ryo::Renderer*>(renderer);
        return reinterpret_cast<RyoBuffer*>(new ryo::Buffer(
            cppRenderer, data, size, static_cast<ryo::BufferType>(type)
        ));
        RYO_C_CATCH(nullptr)
    }

    void ryo_buffer_destroy(RyoBuffer* buffer) {
        RYO_C_TRY
        delete reinterpret_cast<ryo::Buffer*>(buffer);
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_buffer_valid(const RyoBuffer* buffer) {
        RYO_C_REQUIRE(buffer, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<const ryo::Buffer*>(buffer)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RyoPipeline* ryo_pipeline_create(const RyoRenderer* renderer, RyoPipelineDesc desc) {
        RYO_C_REQUIRE(renderer, nullptr)

        RYO_C_TRY
        ryo::PipelineDesc cppDesc{};
        cppDesc.m_shader = static_cast<ryo::BuiltinShader>(desc.shader);
        cppDesc.m_vertexLayout = static_cast<ryo::VertexLayoutType>(desc.vertexLayout);
        cppDesc.blendMode = static_cast<ryo::BlendMode>(desc.blendMode);

        const ryo::Renderer& cppRenderer = *reinterpret_cast<const ryo::Renderer*>(renderer);
        return reinterpret_cast<RyoPipeline*>(new ryo::Pipeline(cppRenderer, cppDesc));
        RYO_C_CATCH(nullptr)
    }

    void ryo_pipeline_destroy(RyoPipeline* pipeline) {
        RYO_C_TRY
        delete reinterpret_cast<ryo::Pipeline*>(pipeline);
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_pipeline_valid(const RyoPipeline* pipeline) {
        RYO_C_REQUIRE(pipeline, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<const ryo::Pipeline*>(pipeline)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RyoStencil* ryo_stencil_create(const RyoRenderer* renderer) {
        RYO_C_REQUIRE(renderer, nullptr)

        RYO_C_TRY
        const ryo::Renderer& cppRenderer = *reinterpret_cast<const ryo::Renderer*>(renderer);
        return reinterpret_cast<RyoStencil*>(new ryo::Stencil(cppRenderer));
        RYO_C_CATCH(nullptr)
    }

    void ryo_stencil_destroy(RyoStencil* stencil) {
        RYO_C_TRY
        delete reinterpret_cast<ryo::Stencil*>(stencil);
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_stencil_valid(const RyoStencil* stencil) {
        RYO_C_REQUIRE(stencil, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<const ryo::Stencil*>(stencil)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_stencil_clear(RyoStencil* stencil) {
        RYO_C_REQUIRE(stencil, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<ryo::Stencil*>(stencil)->clear() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_stencil_empty(const RyoStencil* stencil) {
        RYO_C_REQUIRE(stencil, RYTRUE)

        RYO_C_TRY
        return reinterpret_cast<const ryo::Stencil*>(stencil)->empty() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_stencil_draw_rectangle(RyoStencil* stencil, RyoMatrix4 matrix, const RyoCamera* camera) {
        RYO_C_REQUIRE(stencil, RYFALSE)

        RYO_C_TRY
        ryo::Camera cameraStorage;
        const ryo::Camera* cppCamera = nullptr;
        if (camera) {
            cameraStorage = toCpp(*camera);
            cppCamera = &cameraStorage;
        }

        return reinterpret_cast<ryo::Stencil*>(stencil)->drawRectangle(toCpp(matrix), cppCamera) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_stencil_draw_rounded_rectangle(RyoStencil* stencil, RyoMatrix4 matrix, float radius, const RyoCamera* camera) {
        RYO_C_REQUIRE(stencil, RYFALSE)

        RYO_C_TRY
        ryo::Camera cameraStorage;
        const ryo::Camera* cppCamera = nullptr;
        if (camera) {
            cameraStorage = toCpp(*camera);
            cppCamera = &cameraStorage;
        }

        return reinterpret_cast<ryo::Stencil*>(stencil)->drawRoundedRectangle(toCpp(matrix), radius, cppCamera) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_stencil_draw_oval(RyoStencil* stencil, RyoMatrix4 matrix, const RyoCamera* camera) {
        RYO_C_REQUIRE(stencil, RYFALSE)

        RYO_C_TRY
        ryo::Camera cameraStorage;
        const ryo::Camera* cppCamera = nullptr;
        if (camera) {
            cameraStorage = toCpp(*camera);
            cppCamera = &cameraStorage;
        }

        return reinterpret_cast<ryo::Stencil*>(stencil)->drawOval(toCpp(matrix), cppCamera) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RyoRenderTarget* ryo_render_target_create(const RyoRenderer* renderer, unsigned int width, unsigned int height) {
        RYO_C_REQUIRE(renderer, nullptr)

        RYO_C_TRY
        const ryo::Renderer& cppRenderer = *reinterpret_cast<const ryo::Renderer*>(renderer);
        return reinterpret_cast<RyoRenderTarget*>(new ryo::RenderTarget(cppRenderer, width, height));
        RYO_C_CATCH(nullptr)
    }

    void ryo_render_target_destroy(RyoRenderTarget* renderTarget) {
        RYO_C_TRY
        delete reinterpret_cast<ryo::RenderTarget*>(renderTarget);
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_render_target_valid(const RyoRenderTarget* renderTarget) {
        RYO_C_REQUIRE(renderTarget, RYFALSE)

        RYO_C_TRY
        return reinterpret_cast<const ryo::RenderTarget*>(renderTarget)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RyoTexture* ryo_render_target_texture_color_get(const RyoRenderTarget* renderTarget) {
        RYO_C_REQUIRE(renderTarget, nullptr)

        RYO_C_TRY
        const ryo::Texture* texture = reinterpret_cast<const ryo::RenderTarget*>(renderTarget)->textureColorGet();
        return reinterpret_cast<RyoTexture*>(const_cast<ryo::Texture*>(texture));
        RYO_C_CATCH(nullptr)
    }

    RyoTexture* ryo_render_target_texture_depth_get(const RyoRenderTarget* renderTarget) {
        RYO_C_REQUIRE(renderTarget, nullptr)

        RYO_C_TRY
        const ryo::Texture* texture = reinterpret_cast<const ryo::RenderTarget*>(renderTarget)->textureDepthGet();
        return reinterpret_cast<RyoTexture*>(const_cast<ryo::Texture*>(texture));
        RYO_C_CATCH(nullptr)
    }
}

#ifndef RYOLIBC_GRAPHICS_H
#define RYOLIBC_GRAPHICS_H

#include <stddef.h>
#include <stdint.h>

#include "exports.h"
#include "math.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct RyoRenderer RyoRenderer;
typedef struct RyoTexture RyoTexture;
typedef struct RyoBuffer RyoBuffer;
typedef struct RyoPipeline RyoPipeline;
typedef struct RyoStencil RyoStencil;
typedef struct RyoRenderTarget RyoRenderTarget;

typedef struct RyoRendererConfig {
    void* nativeWindowHandle;
    int width;
    int height;
    float contentScale;
    /// Set to RYTRUE to synchronize presentation to the display refresh.
    RYBOOL vsync;
} RyoRendererConfig;

typedef struct RyoColor {
    float r;
    float g;
    float b;
    float a;
} RyoColor;

typedef struct RyoPositionVertex {
    float position[3];
} RyoPositionVertex;

typedef struct RyoPositionUVVertex {
    float position[3];
    float uv[2];
} RyoPositionUVVertex;

typedef enum RyoCameraProjectionType {
    RYO_CAMERA_PROJECTION_TYPE_ORTHOGRAPHIC,
    RYO_CAMERA_PROJECTION_TYPE_PERSPECTIVE
} RyoCameraProjectionType;

typedef struct RyoCamera {
    RyoVector3 position;
    RyoVector3 target;
    RyoVector3 up;
    RyoCameraProjectionType projectionType;
    float fovY;
    float orthographicSize;
    float nearPlane;
    float farPlane;
} RyoCamera;

typedef enum RyoTexturePixelFormat {
    RYO_TEXTURE_PIXEL_FORMAT_RGBA8_UNORM,
    RYO_TEXTURE_PIXEL_FORMAT_BGRA8_UNORM
} RyoTexturePixelFormat;

typedef struct RyoTextureDesc {
    unsigned int width;
    unsigned int height;
    RyoTexturePixelFormat format;
    const void* initialPixels;
    unsigned int bytesPerRow;
    RYBOOL updatable;
} RyoTextureDesc;

typedef enum RyoSamplerType {
    RYO_SAMPLER_TYPE_NEAREST,
    RYO_SAMPLER_TYPE_LINEAR,
    RYO_SAMPLER_TYPE_MIN_NEAREST_MAG_LINEAR,
    RYO_SAMPLER_TYPE_MIN_LINEAR_MAG_NEAREST
} RyoSamplerType;

typedef enum RyoBufferType {
    RYO_BUFFER_TYPE_VERTEX,
    RYO_BUFFER_TYPE_INDEX
} RyoBufferType;

typedef enum RyoVertexLayoutType {
    RYO_VERTEX_LAYOUT_POSITION,
    RYO_VERTEX_LAYOUT_POSITION_UV
} RyoVertexLayoutType;

typedef enum RyoBlendMode {
    RYO_BLEND_MODE_OPAQUE,
    RYO_BLEND_MODE_ALPHA,
    RYO_BLEND_MODE_ADDITIVE
} RyoBlendMode;

typedef enum RyoBuiltinShader {
    RYO_BUILTIN_SHADER_TEXTURE,
    RYO_BUILTIN_SHADER_COLOR,
    RYO_BUILTIN_SHADER_STENCIL
} RyoBuiltinShader;

typedef enum RyoBuiltinPipeline {
    RYO_BUILTIN_PIPELINE_COLOR,
    RYO_BUILTIN_PIPELINE_TEXTURE,
    RYO_BUILTIN_PIPELINE_STENCIL
} RyoBuiltinPipeline;

typedef struct RyoPipelineDesc {
    RyoBuiltinShader shader;
    RyoVertexLayoutType vertexLayout;
    RyoBlendMode blendMode;
} RyoPipelineDesc;

typedef enum RyoCullMode {
    RYO_CULL_MODE_NONE,
    RYO_CULL_MODE_FRONT,
    RYO_CULL_MODE_BACK
} RyoCullMode;

typedef enum RyoWindingOrder {
    RYO_WINDING_ORDER_CLOCKWISE,
    RYO_WINDING_ORDER_COUNTER_CLOCKWISE
} RyoWindingOrder;

typedef enum RyoFillMode {
    RYO_FILL_MODE_SOLID,
    RYO_FILL_MODE_WIREFRAME
} RyoFillMode;

typedef enum RyoDepthMode {
    RYO_DEPTH_MODE_DISABLED,
    RYO_DEPTH_MODE_READ,
    RYO_DEPTH_MODE_READ_WRITE
} RyoDepthMode;

typedef struct RyoDrawSettings {
    RyoCullMode cullMode;
    RyoWindingOrder windingOrder;
    RyoFillMode fillMode;
    RyoDepthMode depthMode;
    const RyoCamera* camera;
    const RyoPipeline* pipelineOverride;
    const RyoStencil* stencil;
} RyoDrawSettings;

typedef struct RyoDrawCall {
    const RyoPipeline* pipeline;
    const RyoBuffer* vertexBuffer;
    uint32_t vertexStride;
    const RyoBuffer* indexBuffer;
    uint32_t indexCount;
    const RyoTexture** textures;
    RyoSamplerType* samplerTypes;
    uint32_t textureCount;
    const void* vertexUniformData;
    size_t vertexUniformDataSize;
    const void* fragmentUniformData;
    size_t fragmentUniformDataSize;
    RyoCullMode cullMode;
    RyoWindingOrder windingOrder;
    RyoFillMode fillMode;
    RyoDepthMode depthMode;
    const RyoStencil* stencil;
} RyoDrawCall;

RYOLIBC_API RyoRenderer* ryo_renderer_create(RyoRendererConfig config);
RYOLIBC_API RyoRenderer* ryo_renderer_create_shared(RyoRendererConfig config, const RyoRenderer* renderer);
RYOLIBC_API void ryo_renderer_destroy(RyoRenderer* renderer);
RYOLIBC_API RYBOOL ryo_renderer_valid(const RyoRenderer* renderer);
RYOLIBC_API RYBOOL ryo_renderer_resize(RyoRenderer* renderer, unsigned int width, unsigned int height);
RYOLIBC_API RYBOOL ryo_renderer_size_get(const RyoRenderer* renderer, unsigned int* outWidth, unsigned int* outHeight);
RYOLIBC_API RYBOOL ryo_renderer_content_scale_get(RyoRenderer* renderer, float* outScale);
RYOLIBC_API RYBOOL ryo_renderer_content_scale_set(RyoRenderer* renderer, float scale);
RYOLIBC_API RYBOOL ryo_renderer_vsync_get(const RyoRenderer* renderer, RYBOOL* outEnabled);
RYOLIBC_API RYBOOL ryo_renderer_vsync_set(RyoRenderer* renderer, RYBOOL enabled);
RYOLIBC_API RYBOOL ryo_renderer_frame_begin(RyoRenderer* renderer);
RYOLIBC_API RYBOOL ryo_renderer_frame_end(RyoRenderer* renderer);
RYOLIBC_API RyoPipeline* ryo_renderer_pipeline_builtin_get(const RyoRenderer* renderer, RyoBuiltinPipeline builtinPipeline);
RYOLIBC_API void ryo_renderer_draw_pass_begin(RyoRenderer* renderer, RyoRenderTarget* renderTarget, const RyoColor* clearColor);
RYOLIBC_API void ryo_renderer_draw_pass_end(RyoRenderer* renderer);
RYOLIBC_API RYBOOL ryo_renderer_draw_ex(const RyoRenderer* renderer, const RyoDrawCall* draw);
RYOLIBC_API RYBOOL ryo_renderer_draw_rect_color(const RyoRenderer* renderer, RyoColor color, RyoMatrix4 matrix, const RyoDrawSettings* settings);
RYOLIBC_API RYBOOL ryo_renderer_draw_rect_texture(const RyoRenderer* renderer, const RyoTexture* texture, RyoSamplerType samplerType, RyoColor color, RyoMatrix4 matrix, const RyoDrawSettings* settings);
RYOLIBC_API RYBOOL ryo_renderer_draw_mesh_texture(const RyoRenderer* renderer, const RyoBuffer* vertexBuffer, const RyoBuffer* indexBuffer, uint32_t indexCount, const RyoTexture* texture, RyoSamplerType samplerType, RyoColor color, RyoMatrix4 matrix, const RyoDrawSettings* settings);

RYOLIBC_API RyoTexture* ryo_texture_create(const RyoRenderer* renderer, RyoTextureDesc desc);
RYOLIBC_API void ryo_texture_destroy(RyoTexture* texture);
RYOLIBC_API RYBOOL ryo_texture_valid(const RyoTexture* texture);
RYOLIBC_API RYBOOL ryo_texture_update(RyoTexture* texture, const void* pixels, unsigned int bytesPerRow);
RYOLIBC_API RYBOOL ryo_texture_update_region(RyoTexture* texture, unsigned int x, unsigned int y, unsigned int width, unsigned int height, const void* pixels, unsigned int bytesPerRow);

RYOLIBC_API RyoBuffer* ryo_buffer_create(const RyoRenderer* renderer, const void* data, size_t size, RyoBufferType type);
RYOLIBC_API void ryo_buffer_destroy(RyoBuffer* buffer);
RYOLIBC_API RYBOOL ryo_buffer_valid(const RyoBuffer* buffer);

RYOLIBC_API RyoPipeline* ryo_pipeline_create(const RyoRenderer* renderer, RyoPipelineDesc desc);
RYOLIBC_API void ryo_pipeline_destroy(RyoPipeline* pipeline);
RYOLIBC_API RYBOOL ryo_pipeline_valid(const RyoPipeline* pipeline);

RYOLIBC_API RyoStencil* ryo_stencil_create(const RyoRenderer* renderer);
RYOLIBC_API void ryo_stencil_destroy(RyoStencil* stencil);
RYOLIBC_API RYBOOL ryo_stencil_valid(const RyoStencil* stencil);
RYOLIBC_API RYBOOL ryo_stencil_clear(RyoStencil* stencil);
RYOLIBC_API RYBOOL ryo_stencil_empty(const RyoStencil* stencil);
RYOLIBC_API RYBOOL ryo_stencil_draw_rectangle(RyoStencil* stencil, RyoMatrix4 matrix, const RyoCamera* camera);
RYOLIBC_API RYBOOL ryo_stencil_draw_rounded_rectangle(RyoStencil* stencil, RyoMatrix4 matrix, float radius, const RyoCamera* camera);
RYOLIBC_API RYBOOL ryo_stencil_draw_oval(RyoStencil* stencil, RyoMatrix4 matrix, const RyoCamera* camera);

RYOLIBC_API RyoRenderTarget* ryo_render_target_create(const RyoRenderer* renderer, unsigned int width, unsigned int height);
RYOLIBC_API void ryo_render_target_destroy(RyoRenderTarget* renderTarget);
RYOLIBC_API RYBOOL ryo_render_target_valid(const RyoRenderTarget* renderTarget);
RYOLIBC_API RyoTexture* ryo_render_target_texture_color_get(const RyoRenderTarget* renderTarget);
RYOLIBC_API RyoTexture* ryo_render_target_texture_depth_get(const RyoRenderTarget* renderTarget);

#ifdef __cplusplus
}
#endif

#endif // RYOLIBC_GRAPHICS_H

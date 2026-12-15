#include "../private.h"

namespace ryo {
    bool _rendererPipelineInit(Renderer& renderer, InternalRenderer& internalRenderer) {
        NSError* error = nil;
        id<MTLLibrary> library = nil;

        NSString* bundlePath = [[NSBundle mainBundle] pathForResource:@"shaders" ofType:@"metallib"];
        if (bundlePath) {
            library = [internalRenderer.device newLibraryWithURL:[NSURL fileURLWithPath:bundlePath] error:&error];
        }

        // todo add proper error logging here

        if(!library) {
            NSString* execDir = [[NSBundle mainBundle] resourcePath];
            NSString* fallbackPath = [execDir stringByAppendingPathComponent:@"shaders.metallib"];
            NSURL* fallbackURL = [NSURL fileURLWithPath:fallbackPath];

            library = [internalRenderer.device newLibraryWithURL:fallbackURL error:&error];
        }

        if (!library) {
            errorSet("Failed to locate shaders.metallib");
            return false;
        }

        internalRenderer.shaderLibrary = library;

        PipelineDesc colorDesc = {};
        colorDesc.m_shader = BUILTIN_SHADER_COLOR;
        colorDesc.m_vertexLayout = VERTEX_LAYOUT_POSITION;
        colorDesc.blendMode = BLEND_MODE_OPAQUE;
        internalRenderer.defaultColorPipeline = new Pipeline(renderer, colorDesc);
#if defined(RYO_DEBUG)
        if (!internalRenderer.defaultColorPipeline->valid()) {
            fprintf(stderr, "Failed to create default color pipeline: %s\n", errorGet());
        }
#endif
        RYO_ASSERT_NORETURN(internalRenderer.defaultColorPipeline->valid(), "Failed to create default color pipeline");

        PipelineDesc textureDesc = {};
        textureDesc.m_shader = BUILTIN_SHADER_TEXTURE;
        textureDesc.m_vertexLayout = VERTEX_LAYOUT_POSITION_UV;
        textureDesc.blendMode = BLEND_MODE_OPAQUE;
        internalRenderer.defaultTexturePipeline = new Pipeline(renderer, textureDesc);
#if defined(RYO_DEBUG)
        if (!internalRenderer.defaultTexturePipeline->valid()) {
            fprintf(stderr, "Failed to create default texture pipeline: %s\n", errorGet());
        }
#endif
        RYO_ASSERT_NORETURN(internalRenderer.defaultTexturePipeline->valid(), "Failed to create default texture pipeline");

        PipelineDesc stencilDesc = {};
        stencilDesc.m_shader = BUILTIN_SHADER_STENCIL;
        stencilDesc.m_vertexLayout = VERTEX_LAYOUT_POSITION;
        stencilDesc.blendMode = BLEND_MODE_OPAQUE;
        internalRenderer.stencilPipeline = new Pipeline(renderer, stencilDesc);
#if defined(RYO_DEBUG)
        if (!internalRenderer.stencilPipeline->valid()) {
            fprintf(stderr, "Failed to create stencil pipeline: %s\n", errorGet());
        }
#endif
        RYO_ASSERT_NORETURN(internalRenderer.stencilPipeline->valid(), "Failed to create stencil pipeline");

        return true;
    }
}
#include "../private.h"

namespace ryo {
    Pipeline::Pipeline(const Renderer& renderer, const PipelineDesc& desc) {
        RYO_ENSURE_VOID(renderer.valid(), "Invalid renderer");
        RYO_ENSURE_VOID(!renderer.m_internal->inFrame, "Renderer is in a frame");

        id<MTLDevice> device = renderer.m_internal->device;

        id<MTLLibrary> library = renderer.m_internal->shaderLibrary;
        RYO_ASSERT_VOID(library != nullptr, "No shaderLibrary in renderer");

        NSString* nameStr = _pipelineGetShaderName(desc.m_shader);
        NSString* vertFunNameSuffix = @"_vertex_main";
        NSString* vertFunName = [NSString stringWithFormat:@"%@%@", nameStr, vertFunNameSuffix];
        NSString* fragFunNameSuffix = @"_fragment_main";
        NSString* fragFunName = [NSString stringWithFormat:@"%@%@", nameStr, fragFunNameSuffix];

        id<MTLFunction> vert = [library newFunctionWithName:vertFunName];
        id<MTLFunction> frag = [library newFunctionWithName:fragFunName];

        if (!vert && !frag) {
            errorSet("Failed to find metal shader functions(vertex, fragment): %s, %s", vertFunName.UTF8String, fragFunName.UTF8String);
            return;
        } else if (!vert) {
            errorSet("Failed to find metal shader vertex function: %s", vertFunName.UTF8String);
            [frag release];
            return;
        } else if (!frag) {
            errorSet("Failed to find metal shader fragment function: %s", fragFunName.UTF8String);
            [vert release];
            return;
        }

        MTLVertexDescriptor* vertexDesc = _pipelineGetVertexDescriptor(desc.m_vertexLayout);

        MTLRenderPipelineDescriptor* pipelineDesc = [[MTLRenderPipelineDescriptor alloc] init];
        pipelineDesc.vertexFunction = vert;
        pipelineDesc.vertexDescriptor = vertexDesc;
        pipelineDesc.fragmentFunction = frag;
        pipelineDesc.colorAttachments[0].pixelFormat = MTLPixelFormatBGRA8Unorm;
        pipelineDesc.depthAttachmentPixelFormat = MTLPixelFormatDepth32Float_Stencil8;
        pipelineDesc.stencilAttachmentPixelFormat = MTLPixelFormatDepth32Float_Stencil8;

        if (desc.m_shader == BUILTIN_SHADER_STENCIL) {
            pipelineDesc.colorAttachments[0].writeMask = MTLColorWriteMaskNone;
        } else {
            _pipelineSetBlendMode(pipelineDesc, desc.blendMode);
        }

        NSError* error = nil;
        id<MTLRenderPipelineState> pso = [device newRenderPipelineStateWithDescriptor:pipelineDesc error:&error];

        if (error) {
            errorSet("Failed to create pipeline: %s", error.localizedDescription.UTF8String);
            [vert release];
            [frag release];
            [pipelineDesc release];
            return;
        }

        [vert release];
        [frag release];
        [pipelineDesc release];

        InternalPipeline* intern = new InternalPipeline;
        intern->pso = pso;

        m_internal = intern;
    }

    Pipeline::~Pipeline() {
        if (!m_internal)
            return;

        if (m_internal->pso)
            [m_internal->pso release];
        
        delete m_internal;
    }

    Pipeline::Pipeline(Pipeline&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    Pipeline& Pipeline::operator=(Pipeline&& other) {
        if (this == &other)
            return *this;
        
        if (m_internal) {
            if (m_internal->pso)
                [m_internal->pso release];
            
            delete m_internal;
        }

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool Pipeline::valid() const {
        return m_internal != nullptr && m_internal->pso != nil;
    }
}

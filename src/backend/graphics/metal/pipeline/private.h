#include "../private.h"

namespace ryo {
    MTLVertexDescriptor* _pipelineGetVertexDescriptor(VertexLayoutType layout);
    void _pipelineSetBlendMode(MTLRenderPipelineDescriptor* pipelineDesc, BlendMode blendMode);
    NSString* _pipelineGetShaderName(BuiltinShader shader);
}
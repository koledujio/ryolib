#include "../private.h"

namespace ryo {
     struct _ShaderSource {
        const char* data;
        SIZE_T size;
        const char* m_debugName;
        const char* m_profile;
    };

    ID3DBlob* _pipelineCompileShader(const _ShaderSource shader);
    void _pipelineRelease(InternalPipeline* pipeline);
    bool _pipelineCreateBlendState(ID3D11Device* device, BlendMode blendMode, ID3D11BlendState** result);
    _ShaderSource _pipelineGetVertexShader(BuiltinShader shader);
    _ShaderSource _pipelineGetPixelShader(BuiltinShader shader);
    bool _pipelineCreateInputLayout(const VertexLayoutType layout, const InternalRenderer& ir, InternalPipeline& pipeline, ID3DBlob* vertexBlob, HRESULT& hr);
}
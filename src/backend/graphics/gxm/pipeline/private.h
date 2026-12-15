#include "../private.h"

namespace ryo {
    void _blendInfoGxmGet(BlendMode mode, SceGxmBlendInfo& outInfo);

    const char* _getVertexShaderFilename(BuiltinShader shader);
    const char* _getFragmentShaderFilename(BuiltinShader shader);

    bool _getVertexLayoutResourceIndexes(
        const SceGxmProgram* vertexProgramData,
        const SceGxmProgram* fragmentProgramData,
        VertexLayoutType layout,
        uint32_t*& registers,
        uint32_t& registerCount,
        const SceGxmProgramParameter**& vertexParameters,
        uint8_t& vertexParameterCount,
        const SceGxmProgramParameter**& fragmentParameters,
        uint8_t& fragmentParameterCount
    );
    bool _getVertexLayoutAttributes(
        VertexLayoutType layout,
        uint32_t* registers,
        uint32_t registerCount, 
        SceGxmVertexAttribute*& attributes,
        size_t& attributeSize,
        uint32_t& attributeCount
    );

    void* _loadBinaryFile(const char* path, size_t& size);

    void _destroyPipeline(InternalPipeline* intern);
}
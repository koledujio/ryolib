#include "../private.h"

#include <cstdio>
#include <cstdlib>
#include <cstddef>

namespace ryo {
    Pipeline::Pipeline(const Renderer& renderer, const PipelineDesc& desc) {
        RYO_ENSURE_VOID(renderer.valid(), "Invalid renderer");

        const char* vertexFilename = _getVertexShaderFilename(desc.m_shader);
        const char* fragmentFilename = _getFragmentShaderFilename(desc.m_shader);
        RYO_ASSERT_VOID(vertexFilename != nullptr && fragmentFilename != nullptr, "Failed to get shader filename");

        char vertexPath[256];
        char fragmentPath[256];

        snprintf(vertexPath, sizeof(vertexPath), "shaders/%s", vertexFilename);
        snprintf(fragmentPath, sizeof(fragmentPath), "shaders/%s", fragmentFilename);

        size_t vertexFileSize;
        void* vertexFileData = _loadBinaryFile(vertexPath, vertexFileSize);
        if (vertexFileData == nullptr) {
            errorSet("Failed to load vertex shader binary");
            return;
        }

        size_t fragmentFileSize;
        void* fragmentFileData = _loadBinaryFile(fragmentPath, fragmentFileSize);
        if (fragmentFileData == nullptr) {
            free(vertexFileData);
            errorSet("Failed to load fragment shader binary");
            return;
        }

        SceGxmProgram* vertexProgramData = static_cast<SceGxmProgram*>(vertexFileData);
        SceGxmProgram* fragmentProgramData = static_cast<SceGxmProgram*>(fragmentFileData);

        if (sceGxmProgramCheck(vertexProgramData) < 0 ||
            sceGxmProgramCheck(fragmentProgramData) < 0) {
            free(vertexFileData);
            free(fragmentFileData);
            errorSet("Failed to create vertex program data or fragment program data");
            return;
        }

        SceGxmShaderPatcherId vertexProgramId;
        SceGxmShaderPatcherId fragmentProgramId;

        if (sceGxmShaderPatcherRegisterProgram(renderer.m_internal->shaderPatcher, vertexProgramData, &vertexProgramId) < 0) {
            free(vertexFileData);
            free(fragmentFileData);
            errorSet("Failed to register vertex program data");
            return;
        }

        if (sceGxmShaderPatcherRegisterProgram(renderer.m_internal->shaderPatcher, fragmentProgramData, &fragmentProgramId) < 0) {
            sceGxmShaderPatcherUnregisterProgram(renderer.m_internal->shaderPatcher, vertexProgramId);
            free(vertexFileData);
            free(fragmentFileData);
            errorSet("Failed to register fragment program data");
            return;
        }

        uint32_t registerCount = 0;
        uint32_t* registers = nullptr;
        uint8_t vertexParamCount = 0;
        const SceGxmProgramParameter** vertexParams = nullptr;
        uint8_t fragmentParamCount = 0;
        const SceGxmProgramParameter** fragmentParams = nullptr;
        if (!_getVertexLayoutResourceIndexes(vertexProgramData, fragmentProgramData, desc.m_vertexLayout, registers, registerCount, vertexParams, vertexParamCount, fragmentParams, fragmentParamCount)) {
            sceGxmShaderPatcherUnregisterProgram(renderer.m_internal->shaderPatcher, vertexProgramId);
            sceGxmShaderPatcherUnregisterProgram(renderer.m_internal->shaderPatcher, fragmentProgramId);
            free(vertexFileData);
            free(fragmentFileData);
            errorSet("Failed to get vertex layout resource indexes");
            return;
        }

        uint32_t attributeCount = 0;
        SceGxmVertexAttribute* attributes = nullptr;
        size_t attributeSize = 0;
        if (!_getVertexLayoutAttributes(desc.m_vertexLayout, registers, registerCount, attributes, attributeSize, attributeCount)) {
            delete[] registers;
            sceGxmShaderPatcherUnregisterProgram(renderer.m_internal->shaderPatcher, vertexProgramId);
            sceGxmShaderPatcherUnregisterProgram(renderer.m_internal->shaderPatcher, fragmentProgramId);
            free(vertexFileData);
            free(fragmentFileData);
            errorSet("Failed to register vertex layout attributes");
            return;
        }

        SceGxmVertexStream stream = {};
        stream.stride = attributeSize;
        stream.indexSource = SCE_GXM_INDEX_SOURCE_INDEX_32BIT;

        SceGxmVertexProgram* vertexProgram = nullptr;
        int vertexCreateResult = sceGxmShaderPatcherCreateVertexProgram(
            renderer.m_internal->shaderPatcher,
            vertexProgramId,
            attributes,
            attributeCount,
            &stream,
            1,
            &vertexProgram
        );
        if (vertexCreateResult < 0) {
            delete[] registers;
            delete[] attributes;
            sceGxmShaderPatcherUnregisterProgram(renderer.m_internal->shaderPatcher, vertexProgramId);
            sceGxmShaderPatcherUnregisterProgram(renderer.m_internal->shaderPatcher, fragmentProgramId);
            free(vertexFileData);
            free(fragmentFileData);
            errorSet("Failed to create vertex program");
            return;
        }

        SceGxmBlendInfo blendInfo = {};
        _blendInfoGxmGet(desc.blendMode, blendInfo);

        const SceGxmBlendInfo* blendInfoPtr = nullptr;
        if (desc.m_shader == BUILTIN_SHADER_STENCIL) {
            blendInfo.colorMask = SCE_GXM_COLOR_MASK_NONE;
            blendInfoPtr = &blendInfo;
        } else if (desc.blendMode != BLEND_MODE_OPAQUE) {
            blendInfoPtr = &blendInfo;
        }

        SceGxmFragmentProgram* fragmentProgram = nullptr;
        int fragmentCreateResult = sceGxmShaderPatcherCreateFragmentProgram(
            renderer.m_internal->shaderPatcher,
            fragmentProgramId,
            SCE_GXM_OUTPUT_REGISTER_FORMAT_UCHAR4,
            SCE_GXM_MULTISAMPLE_NONE,
            blendInfoPtr,
            vertexProgramData,
            &fragmentProgram
        );
        if (fragmentCreateResult < 0) {
            // delete vertexprogram
            sceGxmShaderPatcherReleaseVertexProgram(renderer.m_internal->shaderPatcher, vertexProgram);
            delete[] registers;
            delete[] attributes;
            sceGxmShaderPatcherUnregisterProgram(renderer.m_internal->shaderPatcher, vertexProgramId);
            sceGxmShaderPatcherUnregisterProgram(renderer.m_internal->shaderPatcher, fragmentProgramId);
            free(vertexFileData);
            free(fragmentFileData);
            errorSet("Failed to create fragment program");
            return;
        }

        delete[] registers;
        delete[] attributes;

        InternalPipeline* intern = new InternalPipeline;
        intern->shaderPatcher = renderer.m_internal->shaderPatcher;
        intern->vertexFileData = vertexFileData;
        intern->fragmentFileData = fragmentFileData;
        intern->vertexProgramId = vertexProgramId;
        intern->fragmentProgramId = fragmentProgramId;
        intern->vertexProgram = vertexProgram;
        intern->fragmentProgram = fragmentProgram;
        intern->vertexParameters = vertexParams;
        intern->vertexParameterCount = vertexParamCount;
        intern->fragmentParameters = fragmentParams;
        intern->fragmentParameterCount = fragmentParamCount;

        m_internal = intern;
    }

    Pipeline::~Pipeline() {
        _destroyPipeline(m_internal);
    }

    Pipeline::Pipeline(Pipeline&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    Pipeline& Pipeline::operator=(Pipeline&& other) {
        if (this == &other)
            return *this;

        _destroyPipeline(m_internal);

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool Pipeline::valid() const {
        return (m_internal != nullptr &&

                m_internal->shaderPatcher != nullptr &&

                m_internal->vertexFileData != nullptr &&
                m_internal->fragmentFileData != nullptr &&

                m_internal->vertexProgramId != 0 &&
                m_internal->fragmentProgramId != 0 &&

                m_internal->vertexProgram != nullptr &&
                m_internal->fragmentProgram != nullptr);
    }
}
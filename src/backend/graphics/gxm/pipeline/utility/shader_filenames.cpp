#include "../private.h"

namespace ryo {
    const char* _getVertexShaderFilename(BuiltinShader shader) {
        switch (shader) {
            case BUILTIN_SHADER_COLOR:
                return "color_v.gxp";

            case BUILTIN_SHADER_TEXTURE:
                return "texture_v.gxp";

            case BUILTIN_SHADER_STENCIL:
                return "stencil_v.gxp";

            default:
                return nullptr;
        }
    }

    const char* _getFragmentShaderFilename(BuiltinShader shader) {
        switch (shader) {
            case BUILTIN_SHADER_COLOR:
                return "color_f.gxp";

            case BUILTIN_SHADER_TEXTURE:
                return "texture_f.gxp";

            case BUILTIN_SHADER_STENCIL:
                return "stencil_f.gxp";

            default:
                return nullptr;
        }
    }
}
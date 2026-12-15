#include "../private.h"

namespace ryo {
    NSString* _pipelineGetShaderName(BuiltinShader shader) {
        switch (shader) {
            case BUILTIN_SHADER_COLOR:
                return @"color";

            case BUILTIN_SHADER_TEXTURE:
                return @"texture";
            
            case BUILTIN_SHADER_STENCIL:
                return @"stencil";
        }
    }
}
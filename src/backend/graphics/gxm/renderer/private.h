#include "../private.h"

#define DISPLAY_WIDTH 960
#define DISPLAY_HEIGHT 544
#define DISPLAY_STRIDE_IN_PIXELS 1024

namespace ryo {
    extern bool g_gxmInitialized;

    void _rendererDestroy(InternalRenderer*& intern);

    void _displayCallback(const void* callback_data);

    bool _initializeDisplayBuffers(InternalRenderer* intern);

    bool _createContext(InternalRenderer* intern);

    bool _createShaderPatcher(InternalRenderer* intern);

    bool _createDefaultRenderTarget(InternalRenderer* intern);

    bool _createDefaultDepthStencil(InternalRenderer* intern);

    bool _createDefaultPipelines(InternalRenderer* intern, Renderer& renderer);

    bool _createDefaultBuffers(InternalRenderer* intern, Renderer& renderer);
}
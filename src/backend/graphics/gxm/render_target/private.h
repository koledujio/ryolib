#include "../private.h"

namespace ryo {
    bool _renderTargetCreate(const Renderer& renderer, unsigned int width, unsigned int height, InternalRenderTarget* target);
    void _renderTargetDestroy(InternalRenderTarget* target);
}
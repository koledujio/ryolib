#include "../private.h"

namespace ryo {
    void _renderTargetReleaseViews(InternalRenderTarget& renderTarget);
    void _renderTargetRelease(InternalRenderTarget& renderTarget);
    bool _renderTargetCreateTextures(ID3D11Device* device, int width, int height, InternalRenderTarget& result);
}
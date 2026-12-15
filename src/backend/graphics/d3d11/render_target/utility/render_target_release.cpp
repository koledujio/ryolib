#include "../private.h"

namespace ryo {
    void _renderTargetRelease(InternalRenderTarget& renderTarget) {
        _renderTargetReleaseViews(renderTarget);

        if (renderTarget.colorTexture->valid()) {
            delete renderTarget.colorTexture;
        }

        if (renderTarget.depthTexture->valid()) {
            delete renderTarget.depthTexture;
        }
    }
}
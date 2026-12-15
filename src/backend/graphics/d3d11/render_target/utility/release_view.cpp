#include "../private.h"

namespace ryo {
    void _renderTargetReleaseViews(InternalRenderTarget& renderTarget) {
        if (renderTarget.colorView) {
            renderTarget.colorView->Release();
            renderTarget.colorView = nullptr;
        }

        if (renderTarget.depthView) {
            renderTarget.depthView->Release();
            renderTarget.depthView = nullptr;
        }
    }
}
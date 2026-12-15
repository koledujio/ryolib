#include "../private.h"

namespace ryo {
    void _drawGetTargetSize(const InternalRenderer& renderer, int& outWidth, int& outHeight) {
        if (renderer.currentTarget && renderer.currentTarget->valid()) {
            outWidth = renderer.currentTarget->m_internal->width;
            outHeight = renderer.currentTarget->m_internal->height;
        } else {
            outWidth = renderer.width;
            outHeight = renderer.height;
        }
    }

    void _drawActiveTargetSizeGet(const InternalRenderer& renderer, int& outWidth, int& outHeight) {
        _drawGetTargetSize(renderer, outWidth, outHeight);
    }
}
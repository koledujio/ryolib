#include "../private.h"

namespace ryo {
    void _drawGetTargetSize(const InternalRenderer& renderer, int& width, int& height) {
        if (renderer.currentTarget && (*renderer.currentTarget).valid()) {
            width = (*renderer.currentTarget).m_internal->width;
            height = (*renderer.currentTarget).m_internal->height;
            return;
        }

        width = renderer.width;
        height = renderer.height;
    }
}
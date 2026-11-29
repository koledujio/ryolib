#include "../../private.h"

#include <psp2/gxm.h>

namespace ryo {
    void Renderer::frame_begin() {
        RYO_ENSURE_VOID(valid(), "Invalid renderer");
        RYO_ENSURE_VOID(!internal->inFrame, "Renderer already in a frame");

        _DisplayBuffer& buffer = internal->displayBuffers[internal->backBuffer];
        sceGxmPadHeartbeat(&buffer.surface, buffer.sync);

        internal->inFrame = true;
    }

    bool Renderer::frame_end() {
        RYO_ENSURE(valid(), false, "Invalid renderer");
        RYO_ENSURE(internal->inFrame, false, "Renderer is not in a frame");

        _DisplayBuffer& front = internal->displayBuffers[internal->frontBuffer];
        _DisplayBuffer& back = internal->displayBuffers[internal->backBuffer];

        if (sceGxmDisplayQueueAddEntry(front.sync, back.sync, &back.data) < 0) {
            error_set("Failed to add display queue entry");
            return false;
        }

        internal->frontBuffer = internal->backBuffer;
        internal->backBuffer = (internal->backBuffer + 1) % 3;

        internal->inFrame = false;

        return true;
    }
}

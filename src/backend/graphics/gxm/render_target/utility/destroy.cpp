#include "../private.h"

namespace ryo {
    void _renderTargetDestroy(InternalRenderTarget* target) {
        if (!target) return;

        if (target->renderer && target->renderer->valid() && target->renderer->m_internal && target->renderer->m_internal->context) {
            sceGxmFinish(target->renderer->m_internal->context);
        }

        if (target->colorTexture) {
            delete target->colorTexture;
            target->colorTexture = nullptr;
        }

        if (target->sync) {
            sceGxmSyncObjectDestroy(target->sync);
            target->sync = nullptr;
        }

        if (target->depthMem) {
            _memoryFreeGpu(target->depthMem, target->depthMemId);
            target->depthMem = nullptr;
        }

        if (target->colorMem) {
            _memoryFreeGpu(target->colorMem, target->colorMemId);
            target->colorMem = nullptr;
        }

        if (target->renderTarget) {
            sceGxmDestroyRenderTarget(target->renderTarget);
            target->renderTarget = nullptr;
        }
    }
}
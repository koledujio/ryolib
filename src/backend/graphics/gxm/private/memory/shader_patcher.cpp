#include "../private.h"

#include <stdlib.h>
#include <unordered_map>

namespace ryo {
    static std::unordered_map<void*, SceUID> g_patcher_memory_registry;

    void* _memoryPatcherAlloc(void* userdata, SceSize size) {
        return malloc(size);
    }

    void _memoryPatcherFree(void* userdata, void* mem) {
        free(mem);
    }

    void* _memoryPatcherBufferAlloc(void* userdata, SceSize size) {
        size_t alignedSize = _memoryAlignMain(size);

        void* mem = nullptr;
        SceUID memId = -1;

        if (!_memoryAllocGpuRw("gxm_shader_patcher_host_mem", alignedSize, _MEMORY_TYPE_MAIN, mem, memId))
            return nullptr;

        g_patcher_memory_registry[mem] = memId;

        return mem;
    }

    void _memoryPatcherBufferFree(void* userdata, void* mem) {
        if (!mem)
            return;

        auto it = g_patcher_memory_registry.find(mem);
        if (it != g_patcher_memory_registry.end()) {
            SceUID memId = it->second;

            _memoryFreeGpu(mem, memId);

            g_patcher_memory_registry.erase(it);
        }
    }

    void* _memoryPatcherVertexUsseAlloc(void* userdata, SceSize size, unsigned int* usseOffset) {
        size_t alignedSize = _memoryAlignMain(size);

        void* mem = nullptr;
        SceUID memId = -1;
        unsigned int offset = 0;

        if (!_memoryAllocUsse("gxm_shader_patcher_vertex_usse_mem", alignedSize, _USSE_MEMORY_TYPE_VERTEX, mem, memId, offset))
            return nullptr;

        g_patcher_memory_registry[mem] = memId;

        if (usseOffset)
            *usseOffset = offset;

        return mem;
    }

    void _memoryPatcherVertexUsseFree(void* userdata, void* mem) {
        if (!mem)
            return;

        auto it = g_patcher_memory_registry.find(mem);
        if (it != g_patcher_memory_registry.end()) {
            SceUID memId = it->second;

            _memoryFreeUsse(_USSE_MEMORY_TYPE_VERTEX, mem, memId);

            g_patcher_memory_registry.erase(it);
        }
    }

    void* _memoryPatcherFragmentUsseAlloc(void* userdata, SceSize size, unsigned int* usseOffset) {
        size_t alignedSize = _memoryAlignMain(size);

        void* mem = nullptr;
        SceUID memId = -1;
        unsigned int offset = 0;

        if (!_memoryAllocUsse("gxm_shader_patcher_fragment_usse_mem", alignedSize, _USSE_MEMORY_TYPE_FRAGMENT, mem, memId, offset))
            return nullptr;

        g_patcher_memory_registry[mem] = memId;

        if (usseOffset)
            *usseOffset = offset;

        return mem;
    }

    void _memoryPatcherFragmentUsseFree(void* userdata, void* mem) {
        if (!mem)
            return;

        auto it = g_patcher_memory_registry.find(mem);
        if (it != g_patcher_memory_registry.end()) {
            SceUID memId = it->second;

            _memoryFreeUsse(_USSE_MEMORY_TYPE_FRAGMENT, mem, memId);

            g_patcher_memory_registry.erase(it);
        }
    }
}
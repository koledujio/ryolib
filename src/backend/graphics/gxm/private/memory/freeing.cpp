#include "../private.h"

#include <psp2/kernel/sysmem.h>

namespace ryo {
    void _memoryFree(SceUID memId) {
        if (memId >= 0)
            sceKernelFreeMemBlock(memId);
    }

    void _memoryFreeGpu(void* mem, SceUID memId) {
        if (mem)
            sceGxmUnmapMemory(mem);

        _memoryFree(memId);
    }

    void _memoryFreeUsse(_USSEMemoryType type, void* mem, SceUID memId) {
        if (mem)
            switch (type) {
                case _USSE_MEMORY_TYPE_FRAGMENT:
                    sceGxmUnmapFragmentUsseMemory(mem);
                    break;
                
                case _USSE_MEMORY_TYPE_VERTEX:
                    sceGxmUnmapVertexUsseMemory(mem);
                    break;
            }
        
        _memoryFree(memId);
    }
}
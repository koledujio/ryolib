#include "../../private.h"

#include <cstring>
#include <psp2/kernel/sysmem.h>
#include <psp2/kernel/cpu.h>

namespace ryo {
    Buffer::Buffer(const Renderer& renderer, const void* data, size_t size, BufferType type) {
        RYO_ENSURE_VOID(renderer.valid(), "Invalid renderer");
        RYO_ENSURE_VOID(data != nullptr, "Null buffer data");
        RYO_ENSURE_VOID(size > 0, "Invalid data size");

        size_t alignedSize = _memoryAlignMain(size);

        void* mem = nullptr;
        SceUID memId = -1;
        if (!_memoryAllocGpuRw(
            type == BUFFER_TYPE_VERTEX ? "buffer_vertex" : "buffer_index",
            alignedSize,
            _MEMORY_TYPE_UNCACHE,
            mem,
            memId
        )) {
            errorSet("Failed to allocate memory for buffer %s", errorGet());
            return;
        }

        memcpy(mem, data, size);

        InternalBuffer* intern = new InternalBuffer;
        intern->renderer = &renderer;
        intern->mem = mem;
        intern->memId = memId;
        intern->size = alignedSize;
        intern->type = type;

        m_internal = intern;
    }

    Buffer::~Buffer() {
        if (!m_internal)
            return;

        if (m_internal->mem != nullptr && m_internal->memId >= 0) {
            if (m_internal->renderer && m_internal->renderer->valid() && m_internal->renderer->m_internal && m_internal->renderer->m_internal->context) {
                sceGxmFinish(m_internal->renderer->m_internal->context);
            }
            _memoryFreeGpu(m_internal->mem, m_internal->memId);
        }

        delete m_internal;
    }

    Buffer::Buffer(Buffer&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    Buffer& Buffer::operator=(Buffer&& other) {
        if (this == &other)
            return *this;

        if (m_internal) {
            if (m_internal->mem != nullptr && m_internal->memId >= 0) {
                if (m_internal->renderer && m_internal->renderer->valid() && m_internal->renderer->m_internal && m_internal->renderer->m_internal->context) {
                    sceGxmFinish(m_internal->renderer->m_internal->context);
                }
                _memoryFreeGpu(m_internal->mem, m_internal->memId);
            }

            delete m_internal;
        }

        m_internal = other.m_internal;
        other.m_internal = nullptr;
        
        return *this;
    }

    bool Buffer::valid() const {
        return (m_internal != nullptr &&
                m_internal->mem != nullptr &&
                m_internal->memId >= 0 &&
                m_internal->size > 0);
    }
}
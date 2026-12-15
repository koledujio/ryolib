#include "../../private.h"

namespace ryo {
    Buffer::Buffer(const Renderer& renderer, const void *data, size_t size, BufferType type) {
        RYO_ENSURE_VOID(renderer.valid(), "Invalid renderer");
        RYO_ENSURE_VOID(!renderer.m_internal->inFrame, "Renderer is in a frame");

        id<MTLDevice> device = renderer.m_internal->device;
        id<MTLBuffer> mtlBuffer = [device newBufferWithBytes:data length:size options:MTLResourceStorageModeShared];

        InternalBuffer* intern = new InternalBuffer;
        intern->buffer = mtlBuffer;

        m_internal = intern;
    }

    Buffer::~Buffer() {
        if (!m_internal)
            return;

        if (m_internal->buffer)
            [m_internal->buffer release];

        delete m_internal;
    }

    Buffer::Buffer(Buffer&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    Buffer& Buffer::operator=(Buffer&& other) {
        if (this == &other)
            return *this;
        
        if (m_internal) {
            if (m_internal->buffer != nil)
                [m_internal->buffer release];

            delete m_internal;
        }

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool Buffer::valid() const {
        return m_internal != nullptr && m_internal->buffer != nil;
    }
}

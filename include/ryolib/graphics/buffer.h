#pragma once

#include <cstddef>

#include "basic_types.h"

namespace ryo {
    // Forward declarations
    struct Renderer;

    /**
     * @brief Backend-specific internal implementation struct.
     */
    struct InternalBuffer;

    /**
     * @brief A block of data the graphics subsystem reads while drawing.
     *
     * Buffers hold vertex data or triangle indices and are submitted as part of a
     * @ref DrawCall, refer to @ref BufferType and @ref VertexLayoutType.
     */
    struct Buffer {
        InternalBuffer* internal = nullptr;

        /**
         * @brief Creates a buffer and uploads the data to the graphics device.
         *
         * @param[in] renderer Renderer to create the buffer with.
         * @param[in] data     Data to upload, tightly packed.
         * @param[in] size     Size of the data in bytes.
         * @param[in] type     Type of the buffer.
         *
         * @pre The @p renderer must be valid (@ref Renderer::valid() == true).
         * @pre The @p data pointer has to be non null.
         * @pre @p size has to be greater than 0.
         * @pre No frame has to be in progress on the @p renderer.
         *
         * @note The data is uploaded right away and doesn't have to be kept around.
         * @note The layout of the data is determined by the vertex layout of the pipeline
         * the buffer is drawn with, refer to @ref DrawCall.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see BufferType
         * @see DrawCall
         * @see valid()
         * @see error_get()
         */
        Buffer(const Renderer& renderer, const void* data, size_t size, BufferType type);
        ~Buffer();

        Buffer(const Buffer&) = delete;
        Buffer& operator=(const Buffer&) = delete;

        Buffer(Buffer&&);
        Buffer& operator=(Buffer&&);

        /**
         * @brief Checks if the buffer is valid and initialized.
         *
         * @return True if the buffer is initialized, false otherwise.
         *
         * @see error_get()
         */
        bool valid() const;
    };
}
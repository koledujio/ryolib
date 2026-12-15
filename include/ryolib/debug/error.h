#pragma once

namespace ryo {
    /**
     * @brief Sets the global error value.
     *
     * @param[in] format Formatted C string
     * @param[in] ... Vargs list for formatted string
     */
    void errorSet(const char* format, ...);

    /**
     * @brief Gets the global error value.
     *
     * @return Global error C string, nullptr if cleared.
     */
    const char* errorGet();

    /**
     * @brief Clears the global error value.
     */
    void errorClear();
}
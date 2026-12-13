#pragma once

namespace ryo {
    /**
     * @brief Sets the global error value.
     *
     * @param format Formatted C string
     * @param ... Vargs list for formatted string
     */
    void error_set(const char* format, ...);

    /**
     * @brief Gets the global error value.
     *
     * @return Global error C string, nullptr if cleared.
     */
    const char* error_get();

    /**
     * @brief Clears the global error value.
     */
    void error_clear();
}
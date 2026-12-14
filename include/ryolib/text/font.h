#pragma once

#include "../graphics/texture.h"

namespace ryo {
    /**
     * @brief Forward declaration for backend-specific internal font struct.
     */
    struct InternalFont;

    /**
     * @brief Configuration options for font creation.
     *
     * @see Font
     */
    struct FontConfig {
        /**
         * @brief C string path to ttf or otf font.
         *
         * @note This value must be nullptr for loading from memory to be used.
         */
        const char* path = nullptr;

        /**
         * @brief Pointer to memory containing the ttf or otf font data.
         *
         * @note For this value to be used instead of @ref FontConfig::path, the path must be nullptr.
         * @note The memory buffer must be valid only for the initial @ref Font creation.
         */
        const void* memory = nullptr;

        /// Size of the @ref FontConfig::memory containing the font.
        size_t memorySize = 0;

        /// Size of the font to decode to, in pixels.
        float fontSize = 48.0f;
    };

    /**
     * @brief Text font.
     */
    struct Font {
        InternalFont* internal = nullptr;

        /**
         * @brief Loads a new text font.
         *
         * @pre Either the @ref FontConfig::path or @ref FontConfig::memory and @ref FontConfig::memorySize
         * must be valid for the constructor to not fail. You can check if the creation failed by checking if
         * @ref valid() is equal true.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @param config Configuration options for the new font.
         *
         * @see FontConfig
         * @see valid()
         * @see error_get()
         */
        Font(const FontConfig& config);
        ~Font();

        Font(const Font&) = delete;
        Font& operator=(const Font&) = delete;

        Font(Font&&);
        Font& operator=(Font&&);

        /**
         * @brief Checks if the font is valid and loaded.
         *
         * @return True if the font is valid and loaded, false otherwise.
         *
         * @see error_get()
         */
        bool valid() const;

        /**
         * @brief Adds a fallback font.
         *
         * Adds a fallback font in case a character is not present in the current font.
         * There can be multiple fallback fonts and their priority is earliest first.
         *
         * @pre The font must be valid.
         * @pre The fallback font must be @ref valid(), otherwise this function will always fail.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @param fallback Reference to the fallback font to add.
         *
         * @return True if adding the fallback font succeeded, false otherwise.
         *
         * @see valid()
         * @see fallback_remove()
         * @see fallback_clear()
         */
        bool fallback_add(const Font& fallback);

        /**
         * @brief Removes a fallback font.
         *
         * @pre The font must be valid.
         * @pre The fallback font must have been added previously and must be valid, otherwise
         * this function will always fail.
         *
         * @param fallback Reference to the fallback font to remove.
         *
         * @see valid()
         * @see fallback_add()
         * @see fallback_clear()
         */
        void fallback_remove(const Font& fallback);

        /**
         * @brief Removes all fallback fonts.
         *
         * @pre The font must be valid.
         *
         * @note If there are no fallback fonts, this function does nothing.
         *
         * @see valid()
         * @see fallback_add()
         * @see fallback_remove()
         */
        void fallback_clear();

        /**
         * @brief Draws a line of text into a pixel buffer using the font.
         *
         * @pre The font must be valid.
         * @pre The text must not be nullptr.
         *
         * @note The pixel buffer must be freed using @ref pixels_free().
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @param[in]  text      C string of the text to be drawn.
         * @param[in]  color     Color the text should be drawn using.
         * @param[out] outWidth  Width of the pixel buffer.
         * @param[out] outHeight Height of the pixel buffer.
         * @param[out] outPixels Pointer to the pixel buffer.
         *
         * @return True if the pixels were drawn, false otherwise.
         *
         * @see valid()
         * @see error_get()
         * @see pixels_free()
         */
        bool pixels_render_line(const char* text, const Color& color, int& outWidth, int& outHeight, void*& outPixels) const;

        /**
         * @brief Frees an earlier allocated pixel buffer of text.
         *
         * @pre The pixel buffer pointer must not be nullptr and must have been earlier allocated
         * by @ref pixels_render_line().
         *
         * @param[in] pixels Pointer to the pixel buffer to be freed.
         *
         * @see pixels_render_line()
         */
        void pixels_free(void* pixels) const;
    };
}
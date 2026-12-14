#pragma once

#include "application.h"
#include "event.h"

namespace ryo {
    /**
     * @brief Forward declaration of internal backend-specific implementation struct.
     */
    struct InternalWindow;

    /**
     * @brief Window behavior flags bitmask.
     *
     * @note None of these apply for console and mobile, the flags are safely ignored,
     * with the exception of @ref WindowFlags::WINDOW_FLAG_STRICT_ORIENTATIONS, which
     * applies to iPadOS.
     *
     * @see Window()
     * @see Window::flags_get()
     * @see Window::flags_set()
     */
    enum WindowFlags : unsigned int {
        WINDOW_FLAG_NONE       = 0,      ///< Default window with no special attributes.
        WINDOW_FLAG_RESIZABLE  = 1 << 0, ///< Allows user resizing and using minimum/maximum window dimensions.
        WINDOW_FLAG_FULLSCREEN = 1 << 1, ///< Spans the entire screen or native display.
        WINDOW_FLAG_BORDERLESS = 1 << 2, ///< Removes window borders and decorations.

        /**
         * @brief Honors the requested display orientations on iPadOS.
         *
         * Applications are required to support every display orientation, so that
         * they can participate in multitasking, which is the default. This flag
         * disables that and honors the requested @ref DisplayOrientations on iPadOS,
         * at the cost of disabling multitasking.
         */
        WINDOW_FLAG_STRICT_ORIENTATIONS = 1 << 3
    };

    struct Window {
        InternalWindow* internal = nullptr;

        /**
         * @brief Creates a new application window with specified properties
         *
         * Initializes a new native OS window or connects to the platform framebuffer.
         *
         * @param[in] app                  Reference to the active @ref Application instance.
         * @param[in] title                UTF-8 window title string.
         * @param[in] width                Requested width in logical pixels.
         * @param[in] height               Requested height in logical pixels.
         * @param[in] flags                Bitmask combination of @ref WindowFlags.
         * @param[in] allowedOrientations  Bitmask combination of @ref DisplayOrientations flags.
         *
         * @pre The @p app must be valid (@ref Application::valid() == true).
         * @pre The @p title pointer must not be null.
         *
         * @note Sizing behavior is dictated by @ref PlatformCapabilities::sizeManagementType.
         * On platforms with a managed framebuffers, @p width and @p height are clamped to
         * an OS-provided size.
         * @note If @ref PlatformCapabilities::windowTitlesSupported is false, the @p title argument
         * is safely ignored.
         * @note On platforms, which have @ref PlatformCapabilities::fixedDefaultOrientation as false,
         * the allowedOrientations parameter controls auto-rotate allowed orientation, otherwise this
         * is safely ignored.
         *
         * @warning If @ref PlatformCapabilities::supportsMultipleWindows is false and another window
         * is currently valid, creation will fail and @ref valid() will return false.
         * @warning Always verify construction success using @ref valid(). In case of failure,
         * call @ref error_get() for error diagnostics and discard the object.
         *
         * @see Application
         * @see PlatformCapabilities
         * @see DisplayOrientations
         * @see SizeManagementType
         * @see valid()
         * @see error_get()
         * @see ~Window()
         * @see nwh_get()
         */
        Window(
            const Application& app,
            const char* title,
            unsigned int width,
            unsigned int height,
            unsigned int flags = WINDOW_FLAG_NONE,
            unsigned int allowedOrientations = ORIENTATION_LANDSCAPE
        );

        /**
         * @brief Destroys the window and releases its resources.
         *
         * Closes the native OS window handles and frees associated internal memory.
         *
         * @note If the window is invalid or in an moved-from state, this operation safely no-ops.
         *
         * @see Window()
         */
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        Window(Window&&);
        Window& operator=(Window&&);

        /**
         * @brief Checks if the window is valid and initialized.
         *
         * Checks if the window is valid, created and the underlying internal resources are initialized.
         * This function should be called after initial window creation to verify if the creation was
         * successful.
         *
         * @return True if the window has a valid native handle and is ready to be used, false otherwise.
         *
         * @see Window()
         */
        bool valid() const;

        /**
         * @brief Gets the window's specific id.
         *
         * The @ref WindowID is specific per-window and set on creation.
         *
         * @pre The window must be valid (@ref valid() == true).
         *
         * @return The window's id, or 0 if the window is invalid.
         *
         * @see valid()
         */
        WindowID id_get() const;

        /**
         * @brief Gets the window's native window handle.
         *
         * @pre The window must be valid (@ref valid() == true).
         *
         * @return Pointer to the window's native window handle, or nullptr if unsupported or invalid.
         *
         * @note Check @ref PlatformCapabilities::nativeWindowHandleSupported to verify if native
         * window handles are supported, if they're not, a null pointer will be returned.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see PlatformCapabilities
         * @see valid()
         * @see error_get()
         */
        void* nwh_get() const;

        /**
         * @brief Gets the title of the window.
         *
         * Gets the current title of the window in the native OS window decoration.
         *
         * @pre The window must be valid (@ref valid() == true).
         *
         * @return Pointer to a null-terminated UTF-8 title string, or nullptr if unsupported or invalid.
         *
         * @note Check @ref PlatformCapabilities::windowTitlesSupported to verify if window titles are
         * supported, if they're not, a null pointer will be returned.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see PlatformCapabilities
         * @see valid()
         * @see error_get()
         * @see title_set()
         */
        const char* title_get() const;

        /**
         * @brief Sets the title of the window.
         *
         * Sets the title of the window in the native OS window decoration.
         *
         * @param[in] title UTF-8 string representing the new window title.
         *
         * @pre The window must be valid (@ref valid() == true).
         * @pre The @p title pointer must not be null.
         *
         * @return True on success, false if unsupported or invalid.
         *
         * @note Check @ref PlatformCapabilities::windowTitlesSupported to determine if the current
         * platform permits custom window titles. If this value is false, this function will always
         * return false.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see PlatformCapabilities
         * @see valid()
         * @see error_get()
         * @see title_get()
         */
        bool title_set(const char* title);

        /**
         * @brief Gets the window's logical dimensions.
         *
         * @param[out] outWidth  The window's width in logical pixels.
         * @param[out] outHeight The window's height in logical pixels.
         *
         * @pre The window must be valid (@ref valid() == true).
         *
         * @return True on success, false if failed or window is invalid.
         *
         * @note On platforms with a managed window size, this function should be used to get the initial
         * managed dimensions.
         * @note If the return value is false, the values weren't changed.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see error_get()
         * @see size_set()
         * @see size_min_get()
         * @see size_min_set()
         * @see size_max_get()
         * @see size_max_set()
         * @see hidpi_scale_get()
         * @see safe_area_insets_get()
         */
        bool size_get(unsigned int& outWidth, unsigned int& outHeight) const;

        /**
         * @brief Sets the window's logical dimensions.
         *
         * @param[in] width  Requested new width in logical pixels.
         * @param[in] height Requested new height in logical pixels.
         *
         * @pre The window must be valid (@ref valid() == true).
         * @pre @p width and @p height must be greater than 0.
         *
         * @return True if resize completed successfully, false on failure or if resizing is unsupported.
         *
         * @note Refer to @ref PlatformCapabilities::sizeManagementType to check if resizing is supported.
         * This function will return false and the resize will fail if the value is other than
         * @ref SizeManagementType::SIZE_FREE_RESIZABLE.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see PlatformCapabilities
         * @see SizeManagementType
         * @see valid()
         * @see error_get()
         * @see size_get()
         * @see size_min_get()
         * @see size_min_set()
         * @see size_max_get()
         * @see size_max_set()
         * @see aspect_ratio_get()
         * @see hidpi_scale_get()
         * @see safe_area_insets_get()
         */
        bool size_set(unsigned int width, unsigned height);

        /**
         * @brief Gets the window's minimum logical dimensions.
         *
         * @param[out] outWidth  The window's minimum width in logical pixels.
         * @param[out] outHeight The window's minimum height in logical pixels.
         *
         * @pre The window must be valid (@ref valid() == true).
         * @pre The window must have the WindowFlags::WINDOW_FLAG_RESIZABLE flag.
         *
         * @return True if retrieving the dimensions was successful, false on failure or if minimum
         * dimensions are unsupported.
         *
         * @note Refer to @ref PlatformCapabilities::sizeManagementType to check if minimum
         * dimensions are supported. If this value is anything other than
         * @ref SizeManagementType::SIZE_FREE_RESIZABLE, this function will return false.
         * @note If the window doesn't have the @ref WindowFlags::WINDOW_FLAG_RESIZABLE flag, this
         * function will return false.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         * @note If the window is invalid or the operation failed, the values won't be changed.
         *
         * @see PlatformCapabilities
         * @see SizeManagementType
         * @see WindowFlags
         * @see valid()
         * @see error_get()
         * @see size_min_set()
         * @see size_get()
         * @see size_set()
         * @see size_max_get()
         * @see size_max_set()
         * @see aspect_ratio_get()
         * @see hidpi_scale_get()
         * @see safe_area_insets_get()
         */
        bool size_min_get(unsigned int& outWidth, unsigned int& outHeight) const;

        /**
         * @brief Sets the window's minimum logical dimensions.
         *
         * @param[in] width  Requested minimum width in logical pixels.
         * @param[in] height Requested minimum height in logical pixels.
         *
         * @pre The window must be valid (@ref valid() == true).
         * @pre The window must have the WindowFlags::WINDOW_FLAG_RESIZABLE flag.
         * @pre @p width and @p height must be greater than 0.
         *
         * @return True if setting the dimensions was successful, false on failure or if minimum
         * dimensions are unsupported.
         *
         * @note Refer to @ref PlatformCapabilities::sizeManagementType to check if minimum
         * dimensions are supported. If this value is anything other than
         * @ref SizeManagementType::SIZE_FREE_RESIZABLE, this function will return false.
         * @note If the window doesn't have the @ref WindowFlags::WINDOW_FLAG_RESIZABLE flag, this
         * function will return false.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see PlatformCapabilities
         * @see SizeManagementType
         * @see WindowFlags
         * @see valid()
         * @see error_get()
         * @see size_min_get()
         * @see size_get()
         * @see size_set()
         * @see size_max_get()
         * @see size_max_set()
         * @see aspect_ratio_get()
         * @see hidpi_scale_get()
         * @see safe_area_insets_get()
         */
        bool size_min_set(unsigned int width, unsigned int height);

        /**
         * @brief Gets the window's maximum logical dimensions.
         *
         * @param[out] outWidth  The window's maximum width in logical pixels.
         * @param[out] outHeight The window's maximum height in logical pixels.
         *
         * @pre The window must be valid (@ref valid() == true).
         * @pre The window must have the WindowFlags::WINDOW_FLAG_RESIZABLE flag.
         *
         * @return True if retrieving the dimensions was successful, false on failure or if maximum
         * dimensions are unsupported.
         *
         * @note Refer to @ref PlatformCapabilities::sizeManagementType to check if maximum
         * dimensions are supported. If this value is anything other than
         * @ref SizeManagementType::SIZE_FREE_RESIZABLE, this function will return false.
         * @note If the window doesn't have the @ref WindowFlags::WINDOW_FLAG_RESIZABLE flag, this
         * function will return false.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         * @note If the window is invalid or the operation failed, the values won't be changed.
         *
         * @see PlatformCapabilities
         * @see SizeManagementType
         * @see WindowFlags
         * @see valid()
         * @see error_get()
         * @see size_max_set()
         * @see size_get()
         * @see size_set()
         * @see size_min_get()
         * @see size_min_set()
         * @see aspect_ratio_get()
         * @see hidpi_scale_get()
         * @see safe_area_insets_get()
         */
        bool size_max_get(unsigned int& outWidth, unsigned int& outHeight) const;

        /**
         * @brief Sets the window's maximum logical dimensions.
         *
         * @param[in] width  Requested maximum width in logical pixels.
         * @param[in] height Requested maximum height in logical pixels.
         *
         * @pre The window must be valid (@ref valid() == true).
         * @pre The window must have the WindowFlags::WINDOW_FLAG_RESIZABLE flag.
         * @pre @p width and @p height must be greater than 0.
         *
         * @return True if setting the dimensions was successful, false on failure or if maximum
         * dimensions are unsupported.
         *
         * @note Refer to @ref PlatformCapabilities::sizeManagementType to check if maximum
         * dimensions are supported. If this value is anything other than
         * @ref SizeManagementType::SIZE_FREE_RESIZABLE, this function will return false.
         * @note If the window doesn't have the @ref WindowFlags::WINDOW_FLAG_RESIZABLE flag, this
         * function will return false.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see PlatformCapabilities
         * @see SizeManagementType
         * @see WindowFlags
         * @see valid()
         * @see error_get()
         * @see size_max_get()
         * @see size_get()
         * @see size_set()
         * @see size_min_get()
         * @see size_min_set()
         * @see aspect_ratio_get()
         * @see hidpi_scale_get()
         * @see safe_area_insets_get()
         */
        bool size_max_set(unsigned int width, unsigned int height);

        /**
         * @brief Gets the window's aspect ratio.
         *
         * Calculates the window's aspect ratio from it's current width and height.
         *
         * @pre The window must be valid (@ref valid() == true).
         *
         * @return The window's aspect ratio, or 0.0f if the operation failed or invalid.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see error_get()
         * @see size_get()
         * @see size_set()
         * @see size_min_get()
         * @see size_min_set()
         * @see size_max_get()
         * @see size_max_set()
         * @see hidpi_scale_get()
         * @see safe_area_insets_get()
         */
        float aspect_ratio_get() const;

        /**
         * @brief Gets the window's content scale.
         *
         * Gets how many physical pixels the window covers per logical pixel, which is the scale
         * content that isn't resolution-independent (text and UI bitmaps, for example) should
         * be scaled by in order to match the display's pixel density.
         * For example on an Apple display this works as follows:
         * - 1.0f - Standard resolution,
         * - 2.0f - "Retina" resolution(HiDPI, 2x as much resolution as standard).
         *
         * @pre The window must be valid (@ref valid() == true).
         *
         * @return The window's content scale, 0.0f indicates failure.
         *
         * @note This reflects the display's pixel density on every platform and device type.
         * @note The value changes over time, @ref EventType::EVENT_WINDOW_HIDPI_SCALE_CHANGED
         * is triggered whenever it does.
         * @note The renderer doesn't automatically render at this density, it has to be passed
         * to the renderer in order to render at the window's physical resolution, refer to
         * `RendererConfig::contentScale` and `Renderer::size_get()`.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see EventType::EVENT_WINDOW_HIDPI_SCALE_CHANGED
         * @see valid()
         * @see error_get()
         * @see size_get()
         * @see size_set()
         * @see size_min_get()
         * @see size_min_set()
         * @see size_max_get()
         * @see size_max_set()
         * @see aspect_ratio_get()
         * @see safe_area_insets_get()
         */
        float hidpi_scale_get() const;

        /**
         * @brief Gets the current safe area insets.
         *
         * Gets the safe area insets for the current window dimensions and orientation.
         * The insets are in logical pixels, rotated to match the current display
         * orientation.
         *
         * @pre The window must be valid (@ref valid() == true).
         *
         * @return The window's current safe area insets, or 0.0f in every field if invalid.
         *
         * @note The insets change over time and not only with the window's size, rotating a
         * device moves them to another side of the screen.
         * @ref EventType::EVENT_WINDOW_SAFE_AREA_CHANGED is triggered whenever they do.
         *
         * @see SafeAreaInsets
         * @see DisplayOrientations
         * @see EventType::EVENT_WINDOW_SAFE_AREA_CHANGED
         * @see valid()
         * @see size_get()
         * @see size_set()
         * @see size_min_get()
         * @see size_min_set()
         * @see size_max_get()
         * @see size_max_set()
         * @see aspect_ratio_get()
         * @see hidpi_scale_get()
         */
        SafeAreaInsets safe_area_insets_get() const;

        /**
         * @brief Gets the window's current flags.
         *
         * Gets the current bitmask of flags for the window.
         *
         * @pre The window must be valid (@ref valid() == true).
         *
         * @return The window's current flags, or @ref WindowFlags::WINDOW_FLAG_NONE if window is invalid.
         *
         * @see WindowFlags
         * @see valid()
         * @see flags_set()
         */
        unsigned int flags_get() const;

        /**
         * @brief Sets the window's flags.
         *
         * Updates the window's flags bitmask value.
         *
         * @pre The window must be valid (@ref valid() == true).
         *
         * @param[in] flags Requested bitmask of @ref WindowFlags to be applied.
         *
         * @return True if the flags were updated successfully, false if at least one of the operations failed, unsupported or invalid window.
         *
         * @note This function is only supported for @ref DeviceType::DEVICE_DESKTOP, this can be checked in @ref PlatformCapabilities.
         * On non-desktop device types, this always results in a false return value.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see WindowFlags
         * @see PlatformCapabilities
         * @see DeviceType
         * @see valid()
         * @see flags_set()
         * @see capabilities_get()
         */
        bool flags_set(unsigned int flags);

        /**
         * @brief Gets the currently allowed display orientations.
         *
         * Gets a bitmask of the currently allowed display orientations for auto-rotate.
         *
         * @pre The window must be valid (@ref valid() == true).
         *
         * @return The display's currently allowed display orientations, or
         * @ref DisplayOrientations::ORIENTATION_NONE if unsupported or invalid window.
         *
         * @note Check (@ref PlatformCapabilities::fixedDefaultOrientation == false), to
         * verify if display orientations are supported, if they're not,
         * @ref DisplayOrientations::ORIENTATION_NONE will be returned.
         *
         * @see DisplayOrientations
         * @see PlatformCapabilities
         * @see valid()
         * @see orientations_set()
         */
        unsigned int orientations_get() const;

        /**
         * @brief Sets the currently allowed display orientations.
         *
         * Sets a bitmask value of the currently allowed display orientations for auto-rotate.
         *
         * @pre The window must be valid (@ref valid() == true).
         *
         * @param[in] orientations Bitmask value of requested allowed display orientations
         *
         * @return True on success, false if unsupported or invalid window.
         *
         * @note Check (@ref PlatformCapabilities::fixedDefaultOrientation == false), to
         * verify if display orientations are supported, if they're not, false will be returned.
         * @note iPadOS devices always have the allowed orientations as @ref DisplayOrientations::ORIENTATION_ALL
         * regardless of @p orientations and calls to this function are ignored, unless
         * the @ref WindowFlags::WINDOW_FLAG_STRICT_ORIENTATIONS flags was set during window creation.
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see DisplayOrientations
         * @see PlatformCapabilities
         * @see valid()
         * @see orientations_get()
         */
        bool orientations_set(unsigned int orientations);

        /**
         * @brief Gets the current display orientation.
         *
         * @pre The window must be valid (@ref valid() == true).
         *
         * @return The display's current display orientation, or
         * @ref DisplayOrientations::ORIENTATION_NONE if unsupported or invalid window.
         *
         * @note Check (@ref PlatformCapabilities::fixedDefaultOrientation == false), to
         * verify if display orientations are supported, if they're not,
         * @ref DisplayOrientations::ORIENTATION_NONE will be returned.
         *
         * @see DisplayOrientations
         * @see PlatformCapabilities
         * @see valid()
         * @see orientations_set()
         */
        unsigned int orientation_get() const;
    };
}
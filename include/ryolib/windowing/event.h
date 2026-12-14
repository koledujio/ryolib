#pragma once

#include <cstdint>

namespace ryo {
    /**
     * @brief Window identifier, index, not a globally unique identifier.
     */
    using WindowID = uint32_t;

    /**
     * @brief Display orientations bitmask.
     *
     * @note In order to support multitasking (Split View, Slide Over, Stage Manager) on iPadOS,
     * the application needs to support every orientation. By default for iPadOS, the allowed orientations
     * are ignored and are automatically set to @ref DisplayOrientations::ORIENTATION_ALL unless the
     * @ref WindowFlags::WINDOW_FLAG_STRICT_ORIENTATIONS flag is set.
     *
     * @see Window()
     * @see Window::orientations_get()
     * @see Window::orientations_set()
     * @see Event
     */
    enum DisplayOrientations : unsigned int {
        ORIENTATION_NONE              = 0,      ///< Default orientation for devices without orientation support.
        ORIENTATION_LANDSCAPE         = 1 << 0, ///< Landscape display orientation
        ORIENTATION_PORTRAIT          = 1 << 1, ///< Portrait display orientation
        ORIENTATION_LANDSCAPE_FLIPPED = 1 << 2, ///< Flipped landscape display orientation
        ORIENTATION_PORTRAIT_FLIPPED  = 1 << 3, ///< Flipped portrait display orientation
        ORIENTATION_ALL               = (1 << 0) | (1 << 1) | (1 << 2) | (1 << 3) ///< Every display orientation.
    };

    /**
     * @brief Safe area insets.
     *
     * The window's safe area insets in logical pixels.
     * Changes based on window dimensions, display orientation and folding state, refer to
     * @ref EventType::EVENT_WINDOW_SAFE_AREA_CHANGED for when they change.
     *
     * TODO: add an event when this changes
     *
     * @see Window
     * @see Window::safe_area_insets_get()
     */
    struct SafeAreaInsets {
        float top = 0.0f;
        float bottom = 0.0f;
        float left = 0.0f;
        float right = 0.0f;
    };

    /**
     * @brief Keyboard key codes.
     *
     * @see Event
     * @see EventType
     */
    enum KeyCode {
        KEY_UNKNOWN = 0, ///< No key / unrecognized key.

        KEY_A, KEY_B, KEY_C, KEY_D, KEY_E, KEY_F, KEY_G, KEY_H, KEY_I, KEY_J,
        KEY_K, KEY_L, KEY_M, KEY_N, KEY_O, KEY_P, KEY_Q, KEY_R, KEY_S, KEY_T,
        KEY_U, KEY_V, KEY_W, KEY_X, KEY_Y, KEY_Z,

        KEY_1, KEY_2, KEY_3, KEY_4, KEY_5, KEY_6, KEY_7, KEY_8, KEY_9, KEY_0,

        KEY_ESCAPE, KEY_RETURN, KEY_SPACE, KEY_TAB, KEY_BACKSPACE,
        KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT,
        KEY_LSHIFT, KEY_RSHIFT, KEY_LCTRL, KEY_RCTRL, KEY_LALT, KEY_RALT,

        KEY_F1, KEY_F2, KEY_F3, KEY_F4, KEY_F5, KEY_F6, KEY_F7, KEY_F8, KEY_F9, KEY_F10, KEY_F11, KEY_F12,
        KEY_F13, KEY_F14, KEY_F15, KEY_F16, KEY_F17, KEY_F18, KEY_F19, KEY_F20, KEY_F21, KEY_F22, KEY_F23, KEY_F24
    };

    /**
     * @brief Mouse buttons.
     *
     * @see Event
     * @see EventType
     */
    enum MouseButton {
        MOUSE_BUTTON_NONE = 0, ///< No button / unrecognized button.
        MOUSE_BUTTON_LEFT,
        MOUSE_BUTTON_MIDDLE,
        MOUSE_BUTTON_RIGHT,
        MOUSE_BUTTON_X1,
        MOUSE_BUTTON_X2
    };

    /**
     * @brief Mouse button state bits.
     *
     * @see Event::data::mouse
     */
    enum MouseButtonFlag {
        MOUSE_BUTTON_FLAG_LEFT = 1u << 0,
        MOUSE_BUTTON_FLAG_MIDDLE = 1u << 1,
        MOUSE_BUTTON_FLAG_RIGHT = 1u << 2,
        MOUSE_BUTTON_FLAG_X1 = 1u << 3,
        MOUSE_BUTTON_FLAG_X2 = 1u << 4
    };

    /**
     * @brief Gamepad controller button types.
     *
     * @see Gamepad
     * @see Event
     * @see EventType
     * @see GamepadAxis
     */
    enum GamepadButton {
        PAD_BUTTON_NONE,       ///< No button pressed / unrecognized button type.

        PAD_BUTTON_DPAD_UP,    ///< Directional pad up button.
        PAD_BUTTON_DPAD_DOWN,  ///< Directional pad down button.
        PAD_BUTTON_DPAD_LEFT,  ///< Directional pad left button.
        PAD_BUTTON_DPAD_RIGHT, ///< Directional pad right button.

        PAD_BUTTON_UP,         ///< Face up button.
        PAD_BUTTON_LEFT,       ///< Face left button.
        PAD_BUTTON_RIGHT,      ///< Face right button.
        PAD_BUTTON_DOWN,       ///< Face down button.

        PAD_BUTTON_START,      ///< Start button.
        PAD_BUTTON_SELECT,     ///< Select button.

        PAD_BUTTON_L1,         ///< Left shoulder button.
        PAD_BUTTON_R1,         ///< Right shoulder button.

        PAD_BUTTON_L3,         ///< Left analog stick press.
        PAD_BUTTON_R3,         ///< Right analog stick press.

        PAD_BUTTON_GUIDE       ///< Guide button.
    };

    /**
     * @brief Gamepad axis types.
     *
     * TODO: figure out how to handle analog-digital triggers and other analog/digital stuff. Currently both digital and analog triggers use GamepadAxis
     *
     * @see Gamepad
     * @see Event
     * @see EventType
     * @see GamepadButton
     */
    enum GamepadAxis {
        PAD_AXIS_NONE,        ///< No axis, unrecognized axis.
        ///< Always 0.0f.

        PAD_AXIS_LEFT_X,      ///< Left analog stick horizontal axis.
        ///< Ranges from -1.0f(left) to 1.0f(right).
        PAD_AXIS_LEFT_Y,      ///< Left analog stick vertical axis.
        ///< Ranges from -1.0f(up) to 1.0f(down).

        PAD_AXIS_RIGHT_X,     ///< Right analog stick horizontal axis.
        ///< Ranges from -1.0f(left) to 1.0f(right).
        PAD_AXIS_RIGHT_Y,     ///< Right analog stick vertical axis.
        ///< Ranges from -1.0f(up) to 1.0f(down).

        PAD_AXIS_TRIGGER_LEFT, ///< Left analog trigger push-in axis.
        ///< Ranges from 0.0f(released) to 1.0f(fully pushed in).
        PAD_AXIS_TRIGGER_RIGHT ///< Right analog trigger push-in axis.
        ///< Ranges from 0.0f(released) to 1.0f(fully pushed in).
    };

    /**
     * @brief Type of @ref Event
     *
     * @see Event
     * @see Window
     * @see Window::event_poll()
     */
    enum EventType {
        /**
         * @brief No event occurred / empty event.
         *
         * Indicates that the event contains no actionable data and can be safely ignored and discarded.
         */
        EVENT_NONE,

        /**
         * @brief Application termination request.
         *
         * Triggered when the OS or user requests the window or application to close.
         * (e.g., clicking the close button in the window decorations, Alt+F4, Command+Q, Command+W).
         *
         * TODO: figure out how to handle mac-style windowless apps / differenciate window close from application close.
         */
        EVENT_QUIT,

        /**
         * @brief Window resized.
         *
         * Triggered when the OS or user requests the window to be resized.
         * Populates the window id in @ref Event::windowId and width and height in logical
         * pixels in @ref Event::data::window::width and @ref Event::data::window::height;
         *
         * @note This can only be triggered if the window has the @ref WindowFlags::WINDOW_FLAG_RESIZEABLE
         * flag enabled and the @ref PlatformCapapabilities::sizeManagmentType is either
         * @ref SizeManagmentType::SIZE_FREE_RESIZABLE or @ref SizeManagmentType::SIZE_MANAGED_RESIZABLE.
         *
         * @see Window
         * @see WindowFlags
         * @see PlatformCapabilities
         * @see SizeManagmentType
         */
        EVENT_WINDOW_RESIZED,

        /**
         * @brief Window content (HiDPI) scale changed.
         *
         * Triggered when the window's content scale has changed, which is the number of
         * physical pixels the window covers per logical pixel. Refer to
         * @ref Window::hidpi_scale_get() to retrieve the new value.
         * Populates the window id in @ref Event::windowId.
         *
         * @note The content scale depends on the display the window is on, so this can be
         * triggered by moving the window between displays with different pixel densities or
         * by the display's scaling changing.
         * @note Platforms with a fixed display density (mobile and console) don't change
         * their content scale, so this event type isn't triggered there. Their render
         * resolution follows the window size instead, refer to
         * @ref EventType::EVENT_WINDOW_RESIZED.
         * @note Content rasterized at a logical size (text, for example) has to be
         * regenerated after this event to stay at the new density.
         *
         * @see Window
         * @see Window::hidpi_scale_get()
         * @see EventType::EVENT_WINDOW_RESIZED
         */
        EVENT_WINDOW_HIDPI_SCALE_CHANGED,

        /**
         * @brief Window safe area changed.
         *
         * Triggered when the window's safe area insets have changed, which is the area of
         * the window that isn't covered by the display's cutouts and system UI (a notch,
         * rounded corners, a home indicator, ...). Refer to
         * @ref Window::safe_area_insets_get() to retrieve the new insets.
         * Populates the window id in @ref Event::windowId.
         *
         * @note The insets are in logical pixels and rotated to match the current display
         * orientation, so rotating the device moves them to another side of the screen
         * without the window's size changing. Content that has to stay visible and
         * reachable has to be laid out inside them.
         * @note This isn't triggered together with @ref EventType::EVENT_WINDOW_RESIZED
         * necessarily, even though the window dimensions, the display orientation and the
         * device's folding state are among the things the insets are based on.
         * @note Platforms without cutouts or system UI inside the window don't have safe
         * area insets, every field is 0.0f there.
         *
         * @see Window
         * @see Window::safe_area_insets_get()
         * @see SafeAreaInsets
         * @see EventType::EVENT_WINDOW_RESIZED
         */
        EVENT_WINDOW_SAFE_AREA_CHANGED,

        /**
         * @brief New gamepad controller available.
         *
         * Triggered when a gamepad becomes available for the window to connect.
         * The gamepad only starts emitting @ref EventType::EVENT_PAD_BUTTON_DOWN,
         * @ref EventType::EVENT_PAD_BUTTON_UP and @ref EventType::EVENT_PAD_AXIS_MOTION
         * if the window explicitly connects to the gamepad controller using it's gamepad id by
         * creating a @ref Gamepad object.
         * Populates the gamepad id in @ref Event::data::pad::id.
         *
         * @note If one or more gamepad controllers are currently connected at the time of window creation,
         * this event type will be added to the event queue in order to allow the window to connect with already connected
         * gamepad controllers to the device.
         *
         * @see Gamepad
         */
        EVENT_PAD_ADDED,

        /**
         * @brief Gamepad controller unavailable.
         *
         * Triggered when a gamepad becomes unavailable for the window to use.
         * If the gamepad that has become unavailable was connected to the window by
         * creating a @ref Gamepad object, the connected @ref Gamepad object must be destroyed.
         * Populates the gamepad id in @ref Event::data::pad::id.
         *
         * @note This event type can be triggered even if the gamepad hasn't been connected by the window,
         * in which case this event can be safely ignored and discarded.
         *
         * @see Gamepad
         */
        EVENT_PAD_REMOVED,

        /**
         * @brief Gamepad controller button pressed down.
         *
         * Triggered when a gamepad's button has been pressed down.
         * Populates the gamepad id in @ref Event::data::pad::id and button type in @ref Event::data::pad::button.
         *
         * @note This event type is only triggered for gamepads that have been connected to by
         * creating a @ref Gamepad object.
         *
         * @see Gamepad
         * @see GamepadButton
         */
        EVENT_PAD_BUTTON_DOWN,

        /**
         * @brief Gamepad controller button released.
         *
         * Triggered when a gamepad's button has been released.
         * Populates the gamepad id in @ref Event::data::pad::id and button type in @ref Event::data::pad::button.
         *
         * @note This event type is only triggered for gamepads that have been connected to by
         * creating a @ref Gamepad object.
         *
         * @see Gamepad
         * @see GamepadButton
         */
        EVENT_PAD_BUTTON_UP,

        /**
         * @brief Gamepad controller's axis has changed.
         *
         * Triggered when a gamepad's axis has changed.
         * A gamepad controller's axis includes controls such as analog sticks and triggers.
         * The value which @ref Event::data::pad::axisValue represents is based on the @ref Event::data::pad::axis,
         * and is documented in @ref GamepadAxis.
         * Populates the gamepad id in @ref Event::data::pad::id, axis type in @ref Event::data::pad::axis,
         * and axis value in @ref Event::data::pad::axisValue.
         *
         * TODO: figure out how to handle ps2/xbox controller's analog buttons.
         *
         * @note This event type is only triggered for gamepads that have been connected to by
         * creating a @ref Gamepad object.
         *
         * @see Gamepad
         * @see GamepadAxis
         */
        EVENT_PAD_AXIS_MOTION,

        /**
         * @brief Keyboard key pressed.
         *
         * Triggered when a keyboard key has been pressed.
         * If the key wasn't physically just pressed and instead the OS repeats the input, the repeat flag is
         * set to true.
         * Populates the window id in @ref Event::windowId, key code in @ref Event::data::key::code
         * and the repeat flag in @ref Event::data::key::isRepeat.
         *
         * @see KeyCode.
         */
        EVENT_KEY_DOWN,

        /**
         * @brief Keyboard key released.
         *
         * Triggered when a keyboard key has been released.
         * Populates the window id in @ref Event::windowId and the key code in @ref Event::data::key::code.
         *
         * @see KeyCode.
         */
        EVENT_KEY_UP,

        /**
         * @brief Mouse pointer moved.
         *
         * Coordinates are in logical pixels relative to the window, with the
         * origin at the top left. Populates @ref Event::windowId,
         * @ref Event::data::mouse::x, @ref Event::data::mouse::y,
         * @ref Event::data::mouse::deltaX, @ref Event::data::mouse::deltaY and
         * @ref Event::data::mouse::buttons.
         */
        EVENT_MOUSE_MOVE,

        /**
         * @brief Mouse button pressed down.
         *
         * Populates @ref Event::windowId, @ref Event::data::mouse::x,
         * @ref Event::data::mouse::y, @ref Event::data::mouse::button,
         * @ref Event::data::mouse::clicks and @ref Event::data::mouse::buttons.
         */
        EVENT_MOUSE_BUTTON_DOWN,

        /**
         * @brief Mouse button released.
         *
         * Populates @ref Event::windowId, @ref Event::data::mouse::x,
         * @ref Event::data::mouse::y, @ref Event::data::mouse::button and
         * @ref Event::data::mouse::buttons.
         */
        EVENT_MOUSE_BUTTON_UP,

        /**
         * @brief Mouse wheel scrolled.
         *
         * Scroll values are normalized so that positive X scrolls right and
         * positive Y scrolls down. Populates @ref Event::windowId,
         * @ref Event::data::mouse::x, @ref Event::data::mouse::y,
         * @ref Event::data::mouse::scrollX and @ref Event::data::mouse::scrollY.
         */
        EVENT_MOUSE_WHEEL,

        /**
         * @brief Touch finger placed down on screen.
         *
         * Triggered when a new touch finger has been placed down on the screen.
         * This event type uses normalized coordinates from -1.0f to 1.0f.
         * If the normalized coordinate represents the x value, -1.0f is the left edge of the screen, and 1.0f is the
         * right edge, else if the normalized coordinate represents the y value, -1.0f is the top edge, and 1.0f is the bottom edge.
         * Populates the window id in @ref Event::windowId, finger id in @ref Event::data::touch::fingerId and normalized coordinates
         * in @ref Event::data::touch::x and @ref Event::data::touch::y.
         */
        EVENT_TOUCH_BEGIN,

        /**
         * @brief Touch finger moved across screen.
         *
         * Triggered when a touch finger has moved across the screen.
         * This event type uses normalized coordinates from -1.0f to 1.0f.
         * If the normalized coordinate represents the x value, -1.0f is the left edge of the screen, and 1.0f is the
         * right edge, else if the normalized coordinate represents the y value, -1.0f is the top edge, and 1.0f is the bottom edge.
         * The @ref Event::data::touch::deltaX and @ref Event::data::touch::deltaY values represent the amount of how much the normalized
         * position of the touch finger has changed since the last @ref EVENT_TOUCH_BEGIN or @ref EVENT_TOUCH_MOVE event type for this
         * finger id.
         * Populates the window id in @ref Event::windowId, finger id in @ref Event::data::touch::fingerId, normalized coordinates in
         * @ref Event::data::touch::x and @ref Event::data::touch::y and the delta values in @ref Event::data::touch::deltaX and @ref Event::data::touch::deltaY.
         */
        EVENT_TOUCH_MOVE,

        /**
         * @brief Touch finger lifted from screen.
         *
         * Triggered when a touch finger has been lifted from the screen.
         * This event type uses normalized coordinates from -1.0f to 1.0f.
         * If the normalized coordinate represents the x value, -1.0f is the left edge of the screen, and 1.0f is the
         * right edge, else if the normalized coordinate represents the y value, -1.0f is the top edge, and 1.0f is the bottom edge.
         * The @ref Event::data::touch::deltaX and @ref Event::data::touch::deltaY values represent the amount of how much the normalized
         * position of the touch finger has changed since the last @ref EVENT_TOUCH_BEGIN or @ref EVENT_TOUCH_MOVE event type for this
         * finger id.
         * Populates the window id in @ref Event::windowId, finger id in @ref Event::data::touch::fingerId, normalized coordinates in
         * @ref Event::data::touch::x and @ref Event::data::touch::y and the delta values in @ref Event::data::touch::deltaX and @ref Event::data::touch::deltaY.
         */
        EVENT_TOUCH_END,

        /**
         * @brief Device orientation changed.
         *
         * Triggered when the device's display orientation has changed.
         * This event can only be triggered when the platform supports different orientations,
         * the device's auto-rotate feature is turned on and the bitmask of allowed orientations is
         * a bitmask of more than one orientation.
         * To check platform orientations compatilibity, look at @ref PlatformCapability::fixedDefaultOrientation.
         * If the value is false, the platform supports different orintations.
         * Populates the new orientation in @ref Event::data::orientation.
         *
         * @see Orientations
         * @see PlatformCapability
         */
        EVENT_DEVICE_ORIENTATION_CHANGED,

        /**
         * @brief Window unfocused.
         *
         * Triggered when the window becomes unfocused.
         * This event can only be triggered on desktop devices @ref DeviceType::DEVICE_DESKTOP.
         * To check the current device type, look at @ref PlatformCapability::deviceType.
         * Populates the window id in @ref Event::windowId.
         *
         * @see PlatformCapability
         * @see DeviceType
         */
        EVENT_PLATFORM_DESKTOP_UNFOCUSED,

        /**
         * @brief Window focused.
         *
         * Triggered when the window becomes focused.
         * This event can only be triggered on desktop devices @ref DeviceType::DEVICE_DESKTOP.
         * To check the current device type, look at @ref PlatformCapability::deviceType.
         * Populates the window id in @ref Event::windowId.
         *
         * @see PlatformCapability
         * @see DeviceType
         */
        EVENT_PLATFORM_DESKTOP_FOCUSED,

        /**
         * @brief Window will enter background.
         *
         * Triggered when the window will enter background.
         * This event can only be triggered on mobile devices @ref DeviceType::DEVICE_MOBILE.
         * To check the current device type, look at @ref PlatformCapability::deviceType.
         *
         * @see PlatformCapability
         * @see DeviceType
         */
        EVENT_PLATFORM_MOBILE_WILL_ENTER_BACKGROUND,

        /**
         * @brief Window will enter foreground.
         *
         * Triggered when the window will enter foreground.
         * This event can only be triggered on mobile devices @ref DeviceType::DEVICE_MOBILE.
         * To check the current device type, look at @ref PlatformCapability::deviceType.
         *
         * @see PlatformCapability
         * @see DeviceType
         */
        EVENT_PLATFORM_MOBILE_WILL_ENTER_FOREGROUND,

        /**
         * @brief Low memory warning.
         *
         * Triggered when the device is running low on memory.
         * Once this event is recieved, it's recommended to free unused or low-priority memory
         * in order to avoid the OS killing the app.
         * This event can only be triggered on mobile devices @ref DeviceType::DEVICE_MOBILE.
         * To check the current device type, look at @ref PlatformCapability::deviceType.
         *
         * @see PlatformCapability
         * @see DeviceType
         */
        EVENT_PLATFORM_MOBILE_LOW_MEMORY
    };

    /**
     * @brief Window event.
     *
     * @see Window
     * @see Window::event_poll()
     * @see EventType
     * @see Gamepad
     * @see GamepadButton
     * @see GamepadAxis
     * @see KeyCode
     * @see DisplayOrientations
     * @see FoldingState
     */
    struct Event {
        EventType type = EVENT_NONE; ///< Type of event
        WindowID windowId = 0; ///< ID of the window this event occured on (0 for global/system events).

        union {
            struct {
                /**
                 * @brief Window width in logical pixels.
                 *
                 * Populated for:
                 * - @ref EventType::EVENT_WINDOW_RESIZED
                 */
                unsigned int width;

                /**
                 * @brief Window height in logical pixels.
                 *
                 * Populated for:
                 * - @ref EventType::EVENT_WINDOW_RESIZED
                 */
                unsigned int height;
            } window;

            struct {
                /**
                 * @brief Gamepad id.
                 *
                 * Populated for:
                 * - @ref EventType::EVENT_PAD_ADDED
                 * - @ref EventType::EVENT_PAD_REMOVED
                 * - @ref EventType::EVENT_PAD_BUTTON_DOWN
                 * - @ref EventType::EVENT_PAD_BUTTON_UP
                 * - @ref EventType::EVENT_PAD_AXIS_MOTION
                 */
                int id;

                /**
                 * @brief Gamepad button.
                 *
                 * Populated for:
                 * - @ref EventType::EVENT_PAD_BUTTON_DOWN
                 * - @ref EventType::EVENT_PAD_BUTTON_UP
                 */
                GamepadButton button;

                /**
                 * @brief Type of gamepad axis.
                 *
                 * Populated for:
                 * - @ref EventType::EVENT_PAD_AXIS_MOTION
                 */
                GamepadAxis axis;

                /**
                 * @brief Gamepad axis value.
                 *
                 * Populated for:
                 * - @ref EventType::EVENT_PAD_AXIS_MOTION
                 */
                float axisValue;
            } pad;

            struct  {
                /**
                 * @brief Keyboard key code.
                 *
                 * Populated for:
                 * - @ref EventType::EVENT_KEY_DOWN
                 * - @ref EventType::EVENT_KEY_UP
                 */
                KeyCode code;

                /**
                 * @brief Keyboard key repeat flag.
                 *
                 * Populated for:
                 * - @ref EventType::EVENT_KEY_DOWN
                 */
                bool isRepeat;
            } key;

            struct {
                /**
                 * @brief Pointer X coordinate in logical pixels.
                 *
                 * Populated for all mouse events.
                 */
                float x;

                /**
                 * @brief Pointer Y coordinate in logical pixels.
                 *
                 * Populated for all mouse events.
                 */
                float y;

                /**
                 * @brief Pointer movement since the previous event in logical pixels.
                 *
                 * Populated for @ref EventType::EVENT_MOUSE_MOVE.
                 */
                float deltaX;

                /**
                 * @brief Pointer movement since the previous event in logical pixels.
                 *
                 * Populated for @ref EventType::EVENT_MOUSE_MOVE.
                 */
                float deltaY;

                /**
                 * @brief Button that changed state.
                 *
                 * Populated for @ref EventType::EVENT_MOUSE_BUTTON_DOWN and
                 * @ref EventType::EVENT_MOUSE_BUTTON_UP.
                 */
                MouseButton button;

                /**
                 * @brief Number of consecutive clicks (1 for single, 2 for double, ...).
                 *
                 * Populated for @ref EventType::EVENT_MOUSE_BUTTON_DOWN.
                 */
                unsigned int clicks;

                /**
                 * @brief Currently held buttons, as @ref MouseButtonFlag bits.
                 *
                 * Populated for @ref EventType::EVENT_MOUSE_MOVE,
                 * @ref EventType::EVENT_MOUSE_BUTTON_DOWN and
                 * @ref EventType::EVENT_MOUSE_BUTTON_UP.
                 */
                unsigned int buttons;

                /**
                 * @brief Horizontal scroll amount, positive to the right.
                 *
                 * Populated for @ref EventType::EVENT_MOUSE_WHEEL.
                 */
                float scrollX;

                /**
                 * @brief Vertical scroll amount, positive downwards.
                 *
                 * Populated for @ref EventType::EVENT_MOUSE_WHEEL.
                 */
                float scrollY;
            } mouse;

            /**
             * @brief Display orientation.
             *
             * Populated for:
             * - @ref EventType::EVENT_DEVICE_ORIENTATION_CHANGED
             */
            DisplayOrientations orientation;

            struct {
                /**
                 * @brief Finger id.
                 *
                 * Populated for:
                 * - @ref EventType::EVENT_TOUCH_BEGIN
                 * - @ref EventType::EVENT_TOUCH_MOVE
                 * - @ref EventType::EVENT_TOUCH_END
                 */
                unsigned int fingerId;

                /**
                 * @brief Finger touch normalized X coordinate.
                 *
                 * The coordinate is normalized as follows:
                 * -1.0f is the left edge.
                 *  1.0f is the right edge.
                 *
                 * Populated for:
                 * - @ref EventType::EVENT_TOUCH_BEGIN
                 * - @ref EventType::EVENT_TOUCH_MOVE
                 * - @ref EventType::EVENT_TOUCH_END
                 */
                float x;

                /**
                 * @brief Finger touch normalized Y coordinate.
                 *
                 * The coordinate is normalized as follows:
                 * -1.0f is the left edge.
                 *  1.0f is the right edge.
                 *
                 * Populated for:
                 * - @ref EventType::EVENT_TOUCH_BEGIN
                 * - @ref EventType::EVENT_TOUCH_MOVE
                 * - @ref EventType::EVENT_TOUCH_END
                 */
                float y;

                /**
                 * @brief Finger touch normalized delta X coordinate.
                 *
                 * This value represents how the X value changed since the last @ref EventType::EVENT_TOUCH_BEGIN
                 * or @ref EventType::EVENT_TOUCH_MOVE event for this finger id.
                 * The coordinate is normalized as follows:
                 * -1.0f is the left edge.
                 *  1.0f is the right edge.
                 *
                 * Populated for:
                 * - @ref EventType::EVENT_TOUCH_MOVE
                 */
                float deltaX;

                /**
                 * @brief Finger touch normalized delta Y coordinate.
                 *
                 * This value represents how the Y value changed since the last @ref EventType::EVENT_TOUCH_BEGIN
                 * or @ref EventType::EVENT_TOUCH_MOVE event for this finger id.
                 * The coordinate is normalized as follows:
                 * -1.0f is the left edge.
                 *  1.0f is the right edge.
                 *
                 * Populated for:
                 * - @ref EventType::EVENT_TOUCH_MOVE
                 */
                float deltaY;
            } touch;
        } data;
    };
}
#ifndef RYOLIBC_WINDOWING_H
#define RYOLIBC_WINDOWING_H

#include <stdint.h>

#include "exports.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef uint32_t RyoWindowID;

typedef struct RyoApplication RyoApplication;
typedef struct RyoWindow RyoWindow;
typedef struct RyoGamepad RyoGamepad;

typedef enum RyoPlatformType {
    RYO_PLATFORM_UNKNOWN,
    RYO_PLATFORM_MACOS,
    RYO_PLATFORM_WINDOWS,
    RYO_PLATFORM_VITA,
    RYO_PLATFORM_IOS
} RyoPlatformType;

typedef enum RyoDeviceType {
    RYO_DEVICE_UNKNOWN,
    RYO_DEVICE_DESKTOP,
    RYO_DEVICE_MOBILE,
    RYO_DEVICE_CONSOLE
} RyoDeviceType;

typedef enum RyoSizeManagementType {
    RYO_SIZE_FREE_FIXED,
    RYO_SIZE_FREE_RESIZABLE,
    RYO_SIZE_MANAGED_FIXED,
    RYO_SIZE_MANAGED_RESIZABLE
} RyoSizeManagementType;

typedef enum RyoWindowFlags {
    RYO_WINDOW_FLAG_NONE = 0,
    RYO_WINDOW_FLAG_RESIZABLE = 1 << 0,
    RYO_WINDOW_FLAG_FULLSCREEN = 1 << 1,
    RYO_WINDOW_FLAG_BORDERLESS = 1 << 2,
    RYO_WINDOW_FLAG_STRICT_ORIENTATIONS = 1 << 3
} RyoWindowFlags;

typedef enum RyoDisplayOrientations {
    RYO_ORIENTATION_NONE = 0,
    RYO_ORIENTATION_LANDSCAPE = 1 << 0,
    RYO_ORIENTATION_PORTRAIT = 1 << 1,
    RYO_ORIENTATION_LANDSCAPE_FLIPPED = 1 << 2,
    RYO_ORIENTATION_PORTRAIT_FLIPPED = 1 << 3,
    RYO_ORIENTATION_ALL = (1 << 0) | (1 << 1) | (1 << 2) | (1 << 3)
} RyoDisplayOrientations;

typedef enum RyoKeyCode {
    RYO_KEY_UNKNOWN = 0,
    RYO_KEY_A, RYO_KEY_B, RYO_KEY_C, RYO_KEY_D, RYO_KEY_E, RYO_KEY_F, RYO_KEY_G,
    RYO_KEY_H, RYO_KEY_I, RYO_KEY_J, RYO_KEY_K, RYO_KEY_L, RYO_KEY_M, RYO_KEY_N,
    RYO_KEY_O, RYO_KEY_P, RYO_KEY_Q, RYO_KEY_R, RYO_KEY_S, RYO_KEY_T, RYO_KEY_U,
    RYO_KEY_V, RYO_KEY_W, RYO_KEY_X, RYO_KEY_Y, RYO_KEY_Z,
    RYO_KEY_1, RYO_KEY_2, RYO_KEY_3, RYO_KEY_4, RYO_KEY_5, RYO_KEY_6, RYO_KEY_7,
    RYO_KEY_8, RYO_KEY_9, RYO_KEY_0,
    RYO_KEY_ESCAPE, RYO_KEY_RETURN, RYO_KEY_SPACE, RYO_KEY_TAB, RYO_KEY_BACKSPACE,
    RYO_KEY_UP, RYO_KEY_DOWN, RYO_KEY_LEFT, RYO_KEY_RIGHT,
    RYO_KEY_LSHIFT, RYO_KEY_RSHIFT, RYO_KEY_LCTRL, RYO_KEY_RCTRL, RYO_KEY_LALT, RYO_KEY_RALT,
    RYO_KEY_F1, RYO_KEY_F2, RYO_KEY_F3, RYO_KEY_F4, RYO_KEY_F5, RYO_KEY_F6,
    RYO_KEY_F7, RYO_KEY_F8, RYO_KEY_F9, RYO_KEY_F10, RYO_KEY_F11, RYO_KEY_F12,
    RYO_KEY_F13, RYO_KEY_F14, RYO_KEY_F15, RYO_KEY_F16, RYO_KEY_F17, RYO_KEY_F18,
    RYO_KEY_F19, RYO_KEY_F20, RYO_KEY_F21, RYO_KEY_F22, RYO_KEY_F23, RYO_KEY_F24
} RyoKeyCode;

typedef enum RyoMouseButton {
    RYO_MOUSE_BUTTON_NONE = 0,
    RYO_MOUSE_BUTTON_LEFT,
    RYO_MOUSE_BUTTON_MIDDLE,
    RYO_MOUSE_BUTTON_RIGHT,
    RYO_MOUSE_BUTTON_X1,
    RYO_MOUSE_BUTTON_X2
} RyoMouseButton;

typedef enum RyoMouseButtonFlag {
    RYO_MOUSE_BUTTON_FLAG_LEFT = 1u << 0,
    RYO_MOUSE_BUTTON_FLAG_MIDDLE = 1u << 1,
    RYO_MOUSE_BUTTON_FLAG_RIGHT = 1u << 2,
    RYO_MOUSE_BUTTON_FLAG_X1 = 1u << 3,
    RYO_MOUSE_BUTTON_FLAG_X2 = 1u << 4
} RyoMouseButtonFlag;

typedef enum RyoGamepadType {
    RYO_PAD_TYPE_UNKNOWN = 0,
    RYO_PAD_TYPE_XBOX_360,
    RYO_PAD_TYPE_XBOX_ONE,
    RYO_PAD_TYPE_PS3,
    RYO_PAD_TYPE_PS4,
    RYO_PAD_TYPE_PS5,
    RYO_PAD_TYPE_SWITCH_PRO,
    RYO_PAD_TYPE_SWITCH_JOYCON_LEFT,
    RYO_PAD_TYPE_SWITCH_JOYCON_RIGHT,
    RYO_PAD_TYPE_SWITCH_JOYCON_PAIR,
    RYO_PAD_TYPE_GAMECUBE,
    RYO_PAD_TYPE_STEAM
} RyoGamepadType;

typedef enum RyoGamepadButton {
    RYO_PAD_BUTTON_NONE,
    RYO_PAD_BUTTON_DPAD_UP,
    RYO_PAD_BUTTON_DPAD_DOWN,
    RYO_PAD_BUTTON_DPAD_LEFT,
    RYO_PAD_BUTTON_DPAD_RIGHT,
    RYO_PAD_BUTTON_UP,
    RYO_PAD_BUTTON_LEFT,
    RYO_PAD_BUTTON_RIGHT,
    RYO_PAD_BUTTON_DOWN,
    RYO_PAD_BUTTON_START,
    RYO_PAD_BUTTON_SELECT,
    RYO_PAD_BUTTON_L1,
    RYO_PAD_BUTTON_R1,
    RYO_PAD_BUTTON_L3,
    RYO_PAD_BUTTON_R3,
    RYO_PAD_BUTTON_GUIDE
} RyoGamepadButton;

typedef enum RyoGamepadAxis {
    RYO_PAD_AXIS_NONE,
    RYO_PAD_AXIS_LEFT_X,
    RYO_PAD_AXIS_LEFT_Y,
    RYO_PAD_AXIS_RIGHT_X,
    RYO_PAD_AXIS_RIGHT_Y,
    RYO_PAD_AXIS_TRIGGER_LEFT,
    RYO_PAD_AXIS_TRIGGER_RIGHT
} RyoGamepadAxis;

typedef enum RyoEventType {
    RYO_EVENT_NONE,
    RYO_EVENT_QUIT,
    RYO_EVENT_WINDOW_RESIZED,
    RYO_EVENT_WINDOW_HIDPI_SCALE_CHANGED,
    RYO_EVENT_WINDOW_SAFE_AREA_CHANGED,
    RYO_EVENT_PAD_ADDED,
    RYO_EVENT_PAD_REMOVED,
    RYO_EVENT_PAD_BUTTON_DOWN,
    RYO_EVENT_PAD_BUTTON_UP,
    RYO_EVENT_PAD_AXIS_MOTION,
    RYO_EVENT_KEY_DOWN,
    RYO_EVENT_KEY_UP,
    RYO_EVENT_MOUSE_MOVE,
    RYO_EVENT_MOUSE_BUTTON_DOWN,
    RYO_EVENT_MOUSE_BUTTON_UP,
    RYO_EVENT_MOUSE_WHEEL,
    RYO_EVENT_TOUCH_BEGIN,
    RYO_EVENT_TOUCH_MOVE,
    RYO_EVENT_TOUCH_END,
    RYO_EVENT_DEVICE_ORIENTATION_CHANGED,
    RYO_EVENT_PLATFORM_DESKTOP_UNFOCUSED,
    RYO_EVENT_PLATFORM_DESKTOP_FOCUSED,
    RYO_EVENT_PLATFORM_MOBILE_WILL_ENTER_BACKGROUND,
    RYO_EVENT_PLATFORM_MOBILE_WILL_ENTER_FOREGROUND,
    RYO_EVENT_PLATFORM_MOBILE_LOW_MEMORY
} RyoEventType;

typedef struct RyoPlatformCapabilities {
    RyoPlatformType platformType;
    RyoDeviceType deviceType;
    RyoSizeManagementType sizeManagementType;
    RYBOOL isTablet;
    RYBOOL fixedDefaultOrientation;
    RYBOOL supportsMultipleWindows;
    RYBOOL controllerSupport;
    RYBOOL keyboardSupport;
    RYBOOL mouseSupport;
    RYBOOL touchSupport;
    RYBOOL windowTitlesSupported;
    RYBOOL nativeWindowHandleSupported;
    RYBOOL quitSupported;
} RyoPlatformCapabilities;

typedef struct RyoSafeAreaInsets {
    float top;
    float bottom;
    float left;
    float right;
} RyoSafeAreaInsets;

typedef struct RyoEventWindowData {
    unsigned int width;
    unsigned int height;
} RyoEventWindowData;

typedef struct RyoEventPadData {
    int id;
    RyoGamepadButton button;
    RyoGamepadAxis axis;
    float axisValue;
} RyoEventPadData;

typedef struct RyoEventKeyData {
    RyoKeyCode code;
    RYBOOL isRepeat;
} RyoEventKeyData;

typedef struct RyoEventMouseData {
    float x;
    float y;
    float deltaX;
    float deltaY;
    RyoMouseButton button;
    unsigned int clicks;
    unsigned int buttons;
    float scrollX;
    float scrollY;
} RyoEventMouseData;

typedef struct RyoEventTouchData {
    unsigned int fingerId;
    float x;
    float y;
    float deltaX;
    float deltaY;
} RyoEventTouchData;

typedef union RyoEventData {
    RyoEventWindowData window;
    RyoEventPadData pad;
    RyoEventKeyData key;
    RyoEventMouseData mouse;
    RyoDisplayOrientations orientation;
    RyoEventTouchData touch;
} RyoEventData;

typedef struct RyoEvent {
    RyoEventType type;
    RyoWindowID windowId;
    RyoEventData data;
} RyoEvent;

RYOLIBC_API RyoApplication* ryo_application_create(void);
RYOLIBC_API void ryo_application_destroy(RyoApplication* application);
RYOLIBC_API RYBOOL ryo_application_valid(const RyoApplication* application);
RYOLIBC_API RYBOOL ryo_application_event_poll(const RyoApplication* application, RyoEvent* outEvent);
RYOLIBC_API RYBOOL ryo_application_capabilities_get(const RyoApplication* application, RyoPlatformCapabilities* outCapabilities);

RYOLIBC_API RyoWindow* ryo_window_create(
    const RyoApplication* application,
    const char* title,
    unsigned int width,
    unsigned int height,
    unsigned int flags,
    unsigned int allowedOrientations
);
RYOLIBC_API void ryo_window_destroy(RyoWindow* window);
RYOLIBC_API RYBOOL ryo_window_valid(const RyoWindow* window);
RYOLIBC_API RyoWindowID ryo_window_id_get(const RyoWindow* window);
RYOLIBC_API void* ryo_window_nwh_get(const RyoWindow* window);
RYOLIBC_API const char* ryo_window_title_get(const RyoWindow* window);
RYOLIBC_API RYBOOL ryo_window_title_set(RyoWindow* window, const char* title);
RYOLIBC_API RYBOOL ryo_window_size_get(const RyoWindow* window, unsigned int* outWidth, unsigned int* outHeight);
RYOLIBC_API RYBOOL ryo_window_size_set(RyoWindow* window, unsigned int width, unsigned int height);
RYOLIBC_API RYBOOL ryo_window_size_min_get(const RyoWindow* window, unsigned int* outWidth, unsigned int* outHeight);
RYOLIBC_API RYBOOL ryo_window_size_min_set(RyoWindow* window, unsigned int width, unsigned int height);
RYOLIBC_API RYBOOL ryo_window_size_max_get(const RyoWindow* window, unsigned int* outWidth, unsigned int* outHeight);
RYOLIBC_API RYBOOL ryo_window_size_max_set(RyoWindow* window, unsigned int width, unsigned int height);
RYOLIBC_API float ryo_window_aspect_ratio_get(const RyoWindow* window);
RYOLIBC_API float ryo_window_hidpi_scale_get(const RyoWindow* window);
RYOLIBC_API RyoSafeAreaInsets ryo_window_safe_area_insets_get(const RyoWindow* window);
RYOLIBC_API unsigned int ryo_window_flags_get(const RyoWindow* window);
RYOLIBC_API RYBOOL ryo_window_flags_set(RyoWindow* window, unsigned int flags);
RYOLIBC_API unsigned int ryo_window_orientations_get(const RyoWindow* window);
RYOLIBC_API RYBOOL ryo_window_orientations_set(RyoWindow* window, unsigned int orientations);
RYOLIBC_API unsigned int ryo_window_orientation_get(const RyoWindow* window);

RYOLIBC_API RyoGamepad* ryo_gamepad_create(const RyoApplication* application, int id);
RYOLIBC_API void ryo_gamepad_destroy(RyoGamepad* gamepad);
RYOLIBC_API RYBOOL ryo_gamepad_valid(const RyoGamepad* gamepad);
RYOLIBC_API const char* ryo_gamepad_name_get(const RyoGamepad* gamepad);
RYOLIBC_API int ryo_gamepad_id_get(const RyoGamepad* gamepad);
RYOLIBC_API RyoGamepadType ryo_gamepad_type_get(const RyoGamepad* gamepad);
RYOLIBC_API RYBOOL ryo_gamepad_rumble_set(const RyoGamepad* gamepad, uint16_t lowFreq, uint16_t highFreq, uint32_t durationMs);
RYOLIBC_API RYBOOL ryo_gamepad_rumble_set_trigger(const RyoGamepad* gamepad, uint16_t leftTrigger, uint16_t rightTrigger, uint32_t durationMs);

#ifdef __cplusplus
}
#endif

#endif // RYOLIBC_WINDOWING_H

#include "private.h"

#include <ryolib/windowing.h>
#include <ryolibc/windowing.h>

#include <cstring>

namespace {
    void copy_capabilities(const ryo::PlatformCapabilities& src, RyoPlatformCapabilities& dst) {
        dst.platformType = static_cast<RyoPlatformType>(src.platformType);
        dst.deviceType = static_cast<RyoDeviceType>(src.deviceType);
        dst.sizeManagementType = static_cast<RyoSizeManagementType>(src.sizeManagementType);
        dst.isTablet = src.isTablet ? RYTRUE : RYFALSE;
        dst.fixedDefaultOrientation = src.fixedDefaultOrientation ? RYTRUE : RYFALSE;
        dst.supportsMultipleWindows = src.supportsMultipleWindows ? RYTRUE : RYFALSE;
        dst.controllerSupport = src.controllerSupport ? RYTRUE : RYFALSE;
        dst.keyboardSupport = src.keyboardSupport ? RYTRUE : RYFALSE;
        dst.mouseSupport = src.mouseSupport ? RYTRUE : RYFALSE;
        dst.touchSupport = src.touchSupport ? RYTRUE : RYFALSE;
        dst.windowTitlesSupported = src.windowTitlesSupported ? RYTRUE : RYFALSE;
        dst.nativeWindowHandleSupported = src.nativeWindowHandleSupported ? RYTRUE : RYFALSE;
        dst.quitSupported = src.quitSupported ? RYTRUE : RYFALSE;
    }

    void copy_event(const ryo::Event& src, RyoEvent& dst) {
        std::memset(&dst, 0, sizeof(dst));
        dst.type = static_cast<RyoEventType>(src.type);
        dst.windowId = src.windowId;

        switch (src.type) {
            case ryo::EVENT_WINDOW_RESIZED:
                dst.data.window.width = src.data.window.width;
                dst.data.window.height = src.data.window.height;
                break;
            case ryo::EVENT_PAD_ADDED:
            case ryo::EVENT_PAD_REMOVED:
            case ryo::EVENT_PAD_BUTTON_DOWN:
            case ryo::EVENT_PAD_BUTTON_UP:
            case ryo::EVENT_PAD_AXIS_MOTION:
                dst.data.pad.id = src.data.pad.id;
                dst.data.pad.button = static_cast<RyoGamepadButton>(src.data.pad.button);
                dst.data.pad.axis = static_cast<RyoGamepadAxis>(src.data.pad.axis);
                dst.data.pad.axisValue = src.data.pad.axisValue;
                break;
            case ryo::EVENT_KEY_DOWN:
            case ryo::EVENT_KEY_UP:
                dst.data.key.code = static_cast<RyoKeyCode>(src.data.key.code);
                dst.data.key.isRepeat = src.data.key.isRepeat ? RYTRUE : RYFALSE;
                break;
            case ryo::EVENT_MOUSE_MOVE:
            case ryo::EVENT_MOUSE_BUTTON_DOWN:
            case ryo::EVENT_MOUSE_BUTTON_UP:
            case ryo::EVENT_MOUSE_WHEEL:
                dst.data.mouse.x = src.data.mouse.x;
                dst.data.mouse.y = src.data.mouse.y;
                dst.data.mouse.deltaX = src.data.mouse.deltaX;
                dst.data.mouse.deltaY = src.data.mouse.deltaY;
                dst.data.mouse.button = static_cast<RyoMouseButton>(src.data.mouse.button);
                dst.data.mouse.clicks = src.data.mouse.clicks;
                dst.data.mouse.buttons = src.data.mouse.buttons;
                dst.data.mouse.scrollX = src.data.mouse.scrollX;
                dst.data.mouse.scrollY = src.data.mouse.scrollY;
                break;
            case ryo::EVENT_TOUCH_BEGIN:
            case ryo::EVENT_TOUCH_MOVE:
            case ryo::EVENT_TOUCH_END:
                dst.data.touch.fingerId = src.data.touch.fingerId;
                dst.data.touch.x = src.data.touch.x;
                dst.data.touch.y = src.data.touch.y;
                dst.data.touch.deltaX = src.data.touch.deltaX;
                dst.data.touch.deltaY = src.data.touch.deltaY;
                break;
            case ryo::EVENT_DEVICE_ORIENTATION_CHANGED:
                dst.data.orientation = static_cast<RyoDisplayOrientations>(src.data.orientation);
                break;
            default:
                break;
        }
    }
}

extern "C" {
    RyoApplication* ryo_application_create(void) {
        RYO_C_TRY
        return reinterpret_cast<RyoApplication*>(new ryo::Application());
        RYO_C_CATCH(nullptr)
    }

    void ryo_application_destroy(RyoApplication* application) {
        RYO_C_TRY
        delete reinterpret_cast<ryo::Application*>(application);
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_application_valid(const RyoApplication* application) {
        if (!application)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Application*>(application)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_application_event_poll(const RyoApplication* application, RyoEvent* outEvent) {
        if (!application || !outEvent)
            return RYFALSE;

        RYO_C_TRY
        ryo::Event event;
        if (!reinterpret_cast<const ryo::Application*>(application)->event_poll(event))
            return RYFALSE;

        copy_event(event, *outEvent);
        return RYTRUE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_application_capabilities_get(const RyoApplication* application, RyoPlatformCapabilities* outCapabilities) {
        if (!application || !outCapabilities)
            return RYFALSE;

        RYO_C_TRY
        const ryo::Application& cppApplication = *reinterpret_cast<const ryo::Application*>(application);
        if (!cppApplication.valid())
            return RYFALSE;

        copy_capabilities(cppApplication.capabilities_get(), *outCapabilities);
        return RYTRUE;
        RYO_C_CATCH(RYFALSE)
    }

    RyoWindow* ryo_window_create(
        const RyoApplication* application,
        const char* title,
        unsigned int width,
        unsigned int height,
        unsigned int flags,
        unsigned int allowedOrientations
    ) {
        if (!application)
            return nullptr;

        RYO_C_TRY
        const ryo::Application& cppApplication = *reinterpret_cast<const ryo::Application*>(application);
        return reinterpret_cast<RyoWindow*>(new ryo::Window(
            cppApplication, title, width, height, flags, allowedOrientations
        ));
        RYO_C_CATCH(nullptr)
    }

    void ryo_window_destroy(RyoWindow* window) {
        RYO_C_TRY
        delete reinterpret_cast<ryo::Window*>(window);
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_window_valid(const RyoWindow* window) {
        if (!window)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Window*>(window)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RyoWindowID ryo_window_id_get(const RyoWindow* window) {
        if (!window)
            return 0;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Window*>(window)->id_get();
        RYO_C_CATCH(0)
    }

    void* ryo_window_nwh_get(const RyoWindow* window) {
        if (!window)
            return nullptr;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Window*>(window)->nwh_get();
        RYO_C_CATCH(nullptr)
    }

    const char* ryo_window_title_get(const RyoWindow* window) {
        if (!window)
            return nullptr;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Window*>(window)->title_get();
        RYO_C_CATCH(nullptr)
    }

    RYBOOL ryo_window_title_set(RyoWindow* window, const char* title) {
        if (!window)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<ryo::Window*>(window)->title_set(title) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_window_size_get(const RyoWindow* window, unsigned int* outWidth, unsigned int* outHeight) {
        if (!window || !outWidth || !outHeight)
            return RYFALSE;

        RYO_C_TRY
        unsigned int width = 0;
        unsigned int height = 0;
        if (!reinterpret_cast<const ryo::Window*>(window)->size_get(width, height))
            return RYFALSE;

        *outWidth = width;
        *outHeight = height;
        return RYTRUE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_window_size_set(RyoWindow* window, unsigned int width, unsigned int height) {
        if (!window)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<ryo::Window*>(window)->size_set(width, height) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_window_size_min_get(const RyoWindow* window, unsigned int* outWidth, unsigned int* outHeight) {
        if (!window || !outWidth || !outHeight)
            return RYFALSE;

        RYO_C_TRY
        unsigned int width = 0;
        unsigned int height = 0;
        if (!reinterpret_cast<const ryo::Window*>(window)->size_min_get(width, height))
            return RYFALSE;

        *outWidth = width;
        *outHeight = height;
        return RYTRUE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_window_size_min_set(RyoWindow* window, unsigned int width, unsigned int height) {
        if (!window)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<ryo::Window*>(window)->size_min_set(width, height) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_window_size_max_get(const RyoWindow* window, unsigned int* outWidth, unsigned int* outHeight) {
        if (!window || !outWidth || !outHeight)
            return RYFALSE;

        RYO_C_TRY
        unsigned int width = 0;
        unsigned int height = 0;
        if (!reinterpret_cast<const ryo::Window*>(window)->size_max_get(width, height))
            return RYFALSE;

        *outWidth = width;
        *outHeight = height;
        return RYTRUE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_window_size_max_set(RyoWindow* window, unsigned int width, unsigned int height) {
        if (!window)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<ryo::Window*>(window)->size_max_set(width, height) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    float ryo_window_aspect_ratio_get(const RyoWindow* window) {
        if (!window)
            return 0.0f;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Window*>(window)->aspect_ratio_get();
        RYO_C_CATCH(0.0f)
    }

    float ryo_window_hidpi_scale_get(const RyoWindow* window) {
        if (!window)
            return 0.0f;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Window*>(window)->hidpi_scale_get();
        RYO_C_CATCH(0.0f)
    }

    RyoSafeAreaInsets ryo_window_safe_area_insets_get(const RyoWindow* window) {
        RyoSafeAreaInsets result{};
        if (!window)
            return result;

        RYO_C_TRY
        ryo::SafeAreaInsets insets = reinterpret_cast<const ryo::Window*>(window)->safe_area_insets_get();
        result.top = insets.top;
        result.bottom = insets.bottom;
        result.left = insets.left;
        result.right = insets.right;
        return result;
        RYO_C_CATCH(result)
    }

    unsigned int ryo_window_flags_get(const RyoWindow* window) {
        if (!window)
            return RYO_WINDOW_FLAG_NONE;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Window*>(window)->flags_get();
        RYO_C_CATCH(RYO_WINDOW_FLAG_NONE)
    }

    RYBOOL ryo_window_flags_set(RyoWindow* window, unsigned int flags) {
        if (!window)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<ryo::Window*>(window)->flags_set(flags) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    unsigned int ryo_window_orientations_get(const RyoWindow* window) {
        if (!window)
            return RYO_ORIENTATION_NONE;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Window*>(window)->orientations_get();
        RYO_C_CATCH(RYO_ORIENTATION_NONE)
    }

    RYBOOL ryo_window_orientations_set(RyoWindow* window, unsigned int orientations) {
        if (!window)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<ryo::Window*>(window)->orientations_set(orientations) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    unsigned int ryo_window_orientation_get(const RyoWindow* window) {
        if (!window)
            return RYO_ORIENTATION_NONE;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Window*>(window)->orientation_get();
        RYO_C_CATCH(RYO_ORIENTATION_NONE)
    }

    RyoGamepad* ryo_gamepad_create(const RyoApplication* application, int id) {
        if (!application)
            return nullptr;

        RYO_C_TRY
        const ryo::Application& cppApplication = *reinterpret_cast<const ryo::Application*>(application);
        return reinterpret_cast<RyoGamepad*>(new ryo::Gamepad(cppApplication, id));
        RYO_C_CATCH(nullptr)
    }

    void ryo_gamepad_destroy(RyoGamepad* gamepad) {
        RYO_C_TRY
        delete reinterpret_cast<ryo::Gamepad*>(gamepad);
        RYO_C_CATCH_VOID
    }

    RYBOOL ryo_gamepad_valid(const RyoGamepad* gamepad) {
        if (!gamepad)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Gamepad*>(gamepad)->valid() ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    const char* ryo_gamepad_name_get(const RyoGamepad* gamepad) {
        if (!gamepad)
            return nullptr;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Gamepad*>(gamepad)->name_get();
        RYO_C_CATCH(nullptr)
    }

    int ryo_gamepad_id_get(const RyoGamepad* gamepad) {
        if (!gamepad)
            return -1;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Gamepad*>(gamepad)->id_get();
        RYO_C_CATCH(-1)
    }

    RyoGamepadType ryo_gamepad_type_get(const RyoGamepad* gamepad) {
        if (!gamepad)
            return RYO_PAD_TYPE_UNKNOWN;

        RYO_C_TRY
        return static_cast<RyoGamepadType>(reinterpret_cast<const ryo::Gamepad*>(gamepad)->type_get());
        RYO_C_CATCH(RYO_PAD_TYPE_UNKNOWN)
    }

    RYBOOL ryo_gamepad_rumble_set(const RyoGamepad* gamepad, uint16_t lowFreq, uint16_t highFreq, uint32_t durationMs) {
        if (!gamepad)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Gamepad*>(gamepad)->rumble_set(lowFreq, highFreq, durationMs) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }

    RYBOOL ryo_gamepad_rumble_set_trigger(const RyoGamepad* gamepad, uint16_t leftTrigger, uint16_t rightTrigger, uint32_t durationMs) {
        if (!gamepad)
            return RYFALSE;

        RYO_C_TRY
        return reinterpret_cast<const ryo::Gamepad*>(gamepad)->rumble_set_trigger(leftTrigger, rightTrigger, durationMs) ? RYTRUE : RYFALSE;
        RYO_C_CATCH(RYFALSE)
    }
}

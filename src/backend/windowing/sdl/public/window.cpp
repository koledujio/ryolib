#include "../private.h"

#include <cstdio>
#include <cstring>

#include <SDL3/SDL_error.h>

#if defined(RYO_LINUX)
#include <X11/Xlib.h>       // Display, Window
#include <wayland-client.h> // wl_display, wl_surface*
#endif

namespace ryo {
    Window::Window(
        const Application& app,
        const char* title,
        unsigned int width,
        unsigned int height,
        unsigned int flags,
        unsigned int allowedOrientations
    ) {
        RYO_ENSURE_VOID(app.valid(), "Invalid application instance provided for window creation");
        RYO_ENSURE_VOID(title != nullptr, "Null title string pointer provided");

        const PlatformCapabilities& capabilities = app.capabilitiesGet();

        uint64_t sdlFlags = 0;

        if (capabilities.deviceType == DEVICE_DESKTOP ||
            capabilities.platformType == PLATFORM_IOS)
            sdlFlags |= SDL_WINDOW_HIGH_PIXEL_DENSITY;

        if (capabilities.deviceType == DEVICE_DESKTOP) {
            if ((flags & WINDOW_FLAG_RESIZABLE) == WINDOW_FLAG_RESIZABLE)
                sdlFlags |= SDL_WINDOW_RESIZABLE;

            if ((flags & WINDOW_FLAG_FULLSCREEN) == WINDOW_FLAG_FULLSCREEN)
                sdlFlags |= SDL_WINDOW_FULLSCREEN;

            if ((flags & WINDOW_FLAG_BORDERLESS) == WINDOW_FLAG_BORDERLESS)
                sdlFlags |= SDL_WINDOW_BORDERLESS;
        }

        unsigned int newWidth = width;
        unsigned int newHeight = height;
        _platformGetForcedResolution(newWidth, newHeight);

        SDL_Window* window = SDL_CreateWindow(title, static_cast<int>(newWidth), static_cast<int>(newHeight), sdlFlags);

        SDL_WindowID id = SDL_GetWindowID(window);
        if (id == 0) {
            SDL_DestroyWindow(window);
            window = nullptr;
        }

        if (!window) {
            errorSet("Failed to create SDL window: %s", SDL_GetError());
            return;
        }

        InternalWindow* intern = new InternalWindow;
        intern->sdlWindow = window;
        intern->title = capabilities.windowTitlesSupported ? title : nullptr;
        intern->flags = (capabilities.deviceType == DEVICE_DESKTOP ||
                         (flags & WINDOW_FLAG_STRICT_ORIENTATIONS) == WINDOW_FLAG_STRICT_ORIENTATIONS)
                            ? flags
                            : WINDOW_FLAG_NONE;
        intern->orientations = capabilities.fixedDefaultOrientation ? ORIENTATION_NONE : allowedOrientations;
        intern->id = static_cast<WindowID>(id);

        m_internal = intern;

        if (!capabilities.fixedDefaultOrientation)
            orientationsSet(allowedOrientations);
    }

    Window::~Window() {
        if (!m_internal)
            return;

        if (m_internal->metalView)
            SDL_Metal_DestroyView(m_internal->metalView);

        if (m_internal->sdlWindow)
            SDL_DestroyWindow(m_internal->sdlWindow);

        delete m_internal;
        m_internal = nullptr;
    }

    Window::Window(Window&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    Window& Window::operator=(Window&& other) {
        if (this == &other)
            return *this;

        if (m_internal) {
            if (m_internal->metalView)
                SDL_Metal_DestroyView(m_internal->metalView);

            if (m_internal->sdlWindow)
                SDL_DestroyWindow(m_internal->sdlWindow);

            delete m_internal;
        }

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool Window::valid() const {
        return m_internal != nullptr && m_internal->sdlWindow != nullptr;
    }

    WindowID Window::idGet() const {
        RYO_ENSURE(valid(), 0, "Invalid window");

        return m_internal->id;
    }

    void* Window::nwhGet() const {
        RYO_ENSURE(valid(), nullptr, "Invalid window");

        const PlatformCapabilities& capabilities = _platformGetCapabilities();
        if (!capabilities.nativeWindowHandleSupported)
            return nullptr;

        SDL_PropertiesID props = SDL_GetWindowProperties(m_internal->sdlWindow);
        if (props == 0) {
            return nullptr;
        }

        #if defined(RYO_WIN32)
        return SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WIN32_HWND_POINTER, nullptr);
        #elif defined(RYO_APPLE_MAC)
        return SDL_GetPointerProperty(props, SDL_PROP_WINDOW_COCOA_WINDOW_POINTER, nullptr);
        #elif defined(RYO_VITA)
        return nullptr;
        #elif defined(RYO_APPLE_IOS)
        // required since i couldn't figure out how to create the view myself later TODO: reimplement this in my code
        if (!m_internal->metalView)
            m_internal->metalView = SDL_Metal_CreateView(m_internal->sdlWindow);
        return m_internal->metalView;
        #elif defined(RYO_LINUX)
        const char* driver = SDL_GetCurrentVideoDriver();
        if (driver == nullptr)
            return nullptr;

        if (SDL_strcmp(driver, "wayland") == 0)
            return SDL_GetPointerProperty(props, SDL_PROP_WINDOW_WAYLAND_SURFACE_POINTER, nullptr);

        if (SDL_strcmp(driver, "x11") == 0)
            return reinterpret_cast<void *>(static_cast<uintptr_t>(SDL_GetNumberProperty(props, SDL_PROP_WINDOW_X11_WINDOW_NUMBER, 0)));

        return nullptr;
        #else
        #pragma error "Native window handle sdl pointer property not specified"
        #endif
    }

    // TODO: add ndt and window type(win32, cocoa, gxm, wayland, x11)

    const char* Window::titleGet() const {
        RYO_ENSURE(valid(), nullptr, "Invalid window");

        const PlatformCapabilities& capabilities = _platformGetCapabilities();
        if (!capabilities.windowTitlesSupported)
            return nullptr;

        return m_internal->title;
    }

    bool Window::titleSet(const char* title) {
        RYO_ENSURE(valid(), false, "Invalid window");

        const PlatformCapabilities& capabilities = _platformGetCapabilities();
        if (!capabilities.windowTitlesSupported)
            return false;

        if (!SDL_SetWindowTitle(m_internal->sdlWindow, title))
            return false;

        m_internal->title = title;

        return true;
    }

    bool Window::sizeGet(unsigned int& outWidth, unsigned int& outHeight) const {
        RYO_ENSURE(valid(), false, "Invalid window");

        int width, height;
        if (!SDL_GetWindowSize(m_internal->sdlWindow, &width, &height))
            return false;

        outWidth = static_cast<unsigned int>(width);
        outHeight = static_cast<unsigned int>(height);

        return true;
    }

    bool Window::sizeSet(unsigned int width, unsigned int height) {
        RYO_ENSURE(valid(), false, "Invalid window");
        RYO_ENSURE(_platformGetCapabilities().sizeManagementType == SIZE_FREE_RESIZABLE, false, "Platform doesn't support resizing windows");

        return SDL_SetWindowSize(m_internal->sdlWindow, static_cast<int>(width), static_cast<int>(height));
    }

    bool Window::sizeMinGet(unsigned int& outWidth, unsigned int& outHeight) const {
        RYO_ENSURE(valid(), false, "Invalid window");
        RYO_ENSURE(_platformGetCapabilities().sizeManagementType == SIZE_FREE_RESIZABLE, false, "Platform doesn't support resizing windows");

        int width, height;
        if (!SDL_GetWindowMinimumSize(m_internal->sdlWindow, &width, &height))
            return false;

        outWidth = static_cast<unsigned int>(width);
        outHeight = static_cast<unsigned int>(height);

        return true;
    }

    bool Window::sizeMinSet(unsigned int width, unsigned int height) {
        RYO_ENSURE(valid(), false, "Invalid window");
        RYO_ENSURE(_platformGetCapabilities().sizeManagementType == SIZE_FREE_RESIZABLE, false, "Platform doesn't support resizing windows");

        return SDL_SetWindowMinimumSize(m_internal->sdlWindow, static_cast<int>(width), static_cast<int>(height));
    }

    bool Window::sizeMaxGet(unsigned int& outWidth, unsigned int& outHeight) const {
        RYO_ENSURE(valid(), false, "Invalid window");
        RYO_ENSURE(_platformGetCapabilities().sizeManagementType == SIZE_FREE_RESIZABLE, false, "Platform doesn't support resizing windows");

        int width, height;
        if (!SDL_GetWindowMaximumSize(m_internal->sdlWindow, &width, &height))
            return false;

        outWidth = static_cast<unsigned int>(width);
        outHeight = static_cast<unsigned int>(height);

        return true;
    }

    bool Window::sizeMaxSet(unsigned int width, unsigned int height) {
        RYO_ENSURE(valid(), false, "Invalid window");
        RYO_ENSURE(_platformGetCapabilities().sizeManagementType == SIZE_FREE_RESIZABLE, false, "Platform doesn't support resizing windows");

        return SDL_SetWindowMaximumSize(m_internal->sdlWindow, static_cast<int>(width), static_cast<int>(height));
    }

    float Window::aspectRatioGet() const {
        RYO_ENSURE(valid(), 0.0f, "Invalid window");

        unsigned int width, height;
        if (!sizeGet(width, height))
            return 0.0f;

        return static_cast<float>(width) / static_cast<float>(height);
    }

    float Window::hidpiScaleGet() const {
        RYO_ENSURE(valid(), 0.0f, "Invalid window");

        return _platformGetContentScale(m_internal->sdlWindow);
    }

    SafeAreaInsets Window::safeAreaInsetsGet() const {
        RYO_ENSURE(valid(), {}, "Invalid window");

        SDL_Rect safeArea;
        if (!SDL_GetWindowSafeArea(m_internal->sdlWindow, &safeArea))
            return {};

        unsigned int width, height;
        if (!sizeGet(width, height))
            return {};

        float insetTop = static_cast<float>(safeArea.y);
        float insetBottom = static_cast<float>(height - (safeArea.y + safeArea.h));
        float insetLeft = static_cast<float>(safeArea.x);
        float insetRight = static_cast<float>(width - (safeArea.x + safeArea.w));

        SafeAreaInsets insets;
        insets.top = insetTop;
        insets.bottom = insetBottom;
        insets.left = insetLeft;
        insets.right = insetRight;

        return insets;
    }

    unsigned int Window::flagsGet() const {
        RYO_ENSURE(valid(), WINDOW_FLAG_NONE, "Invalid window");
        RYO_ENSURE(_platformGetCapabilities().deviceType == DEVICE_DESKTOP, WINDOW_FLAG_NONE, "Window flags aren't supported for this platform");

        return m_internal->flags;
    }

    bool Window::flagsSet(unsigned int flags) {
        RYO_ENSURE(valid(), false, "Invalid window");

        const PlatformCapabilities& capabilities = _platformGetCapabilities();

        bool fail = false;

        unsigned int added = flags & ~m_internal->flags;
        unsigned int removed = m_internal->flags & ~flags;

        if (capabilities.deviceType == DEVICE_DESKTOP) {
            if ((added & WINDOW_FLAG_RESIZABLE) == WINDOW_FLAG_RESIZABLE) {
                if (!SDL_SetWindowResizable(m_internal->sdlWindow, true))
                    fail = true;
            } else if ((removed & WINDOW_FLAG_RESIZABLE) == WINDOW_FLAG_RESIZABLE) {
                if (!SDL_SetWindowResizable(m_internal->sdlWindow, false))
                    fail = true;
            }

            if ((added & WINDOW_FLAG_FULLSCREEN) == WINDOW_FLAG_FULLSCREEN) {
                if (!SDL_SetWindowFullscreen(m_internal->sdlWindow, true))
                    fail = true;
            } else if ((removed & WINDOW_FLAG_FULLSCREEN) == WINDOW_FLAG_FULLSCREEN) {
                if (!SDL_SetWindowFullscreen(m_internal->sdlWindow, false))
                    fail = true;
            }

            if ((added & WINDOW_FLAG_BORDERLESS) == WINDOW_FLAG_BORDERLESS) {
                if (!SDL_SetWindowBordered(m_internal->sdlWindow, false))
                    fail = true;
            } else if ((removed & WINDOW_FLAG_BORDERLESS) == WINDOW_FLAG_BORDERLESS) {
                if (!SDL_SetWindowBordered(m_internal->sdlWindow, true))
                    fail = true;
            }
        }

        m_internal->flags = flags;

        return !fail;
    }

    unsigned int Window::orientationsGet() const {
        RYO_ENSURE(valid(), ORIENTATION_NONE, "Invalid window");

        return _platformGetCapabilities().fixedDefaultOrientation ? ORIENTATION_NONE : m_internal->orientations;
    }

    bool Window::orientationsSet(unsigned int orientations) {
        RYO_ENSURE(valid(), false, "Invalid window");
        RYO_ENSURE(_platformGetCapabilities().fixedDefaultOrientation == false, false, "Platform doesn't support orientations other than default");

        unsigned int effectiveOrientations = orientations;

        if (_platformIsTablet() && (m_internal->flags & WINDOW_FLAG_STRICT_ORIENTATIONS) != WINDOW_FLAG_STRICT_ORIENTATIONS) {
            effectiveOrientations = ORIENTATION_ALL;
        }

        char hintString[256] = "";

        if ((effectiveOrientations & ORIENTATION_LANDSCAPE) == ORIENTATION_LANDSCAPE)
            strcat(hintString, "LandscapeLeft ");

        if ((effectiveOrientations & ORIENTATION_LANDSCAPE_FLIPPED) == ORIENTATION_LANDSCAPE_FLIPPED)
            strcat(hintString, "LandscapeRight ");

        if ((effectiveOrientations & ORIENTATION_PORTRAIT) == ORIENTATION_PORTRAIT)
            strcat(hintString, "Portrait ");

        if ((effectiveOrientations & ORIENTATION_PORTRAIT_FLIPPED) == ORIENTATION_PORTRAIT_FLIPPED)
            strcat(hintString, "PortraitUpsideDown");

        size_t len = strlen(hintString);
        if (len > 0)
            hintString[len - 1] = '\0';

        if (!SDL_SetHint(SDL_HINT_ORIENTATIONS, hintString))
            return false;

        m_internal->orientations = orientations;

        return true;
    }

    unsigned int Window::orientationGet() const {
        RYO_ENSURE(valid(), ORIENTATION_NONE, "Invalid window");
        
        if (_platformGetCapabilities().fixedDefaultOrientation)
            return ORIENTATION_NONE;

        SDL_DisplayID displayId = SDL_GetDisplayForWindow(m_internal->sdlWindow);
        if (displayId == 0)
            return ORIENTATION_NONE;

        SDL_DisplayOrientation orientation = SDL_GetCurrentDisplayOrientation(displayId);

        switch (orientation) {
            case SDL_ORIENTATION_LANDSCAPE:
                return ORIENTATION_LANDSCAPE;
            
            case SDL_ORIENTATION_LANDSCAPE_FLIPPED:
                return ORIENTATION_LANDSCAPE_FLIPPED;

            case SDL_ORIENTATION_PORTRAIT:
                return ORIENTATION_PORTRAIT;
            
            case SDL_ORIENTATION_PORTRAIT_FLIPPED:
                return ORIENTATION_PORTRAIT_FLIPPED;
            
            default:
                return ORIENTATION_NONE;
        }
    }
}

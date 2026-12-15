#include "ryolib/windowing.h"

namespace ryo {
    struct InternalWindow {};

    Window::Window(
        const Application& app,
        const char* title,
        unsigned int width,
        unsigned int height,
        unsigned int flags,
        unsigned int allowedOrientations
    ) {}

    Window::~Window() {}

    Window::Window(Window&&) {}
    Window& Window::operator=(Window&&) {return *this;}

    bool Window::valid() const {return false;}

    WindowID Window::idGet() const {return 0;}

    void* Window::nwhGet() const {return nullptr;}

    const char* Window::titleGet() const {return nullptr;}

    bool Window::titleSet(const char* title) {return false;}

    bool Window::sizeGet(unsigned int& outWidth, unsigned int& outHeight) const {return false;}

    bool Window::sizeSet(unsigned int width, unsigned int height) {return false;}

    bool Window::sizeMinGet(unsigned int& outWidth, unsigned int& outHeight) const {return false;}

    bool Window::sizeMinSet(unsigned int width, unsigned int height) {return false;}

    bool Window::sizeMaxGet(unsigned int& outWidth, unsigned int& outHeight) const {return false;}

    bool Window::sizeMaxSet(unsigned int width, unsigned int height) {return false;}

    float Window::aspectRatioGet() const {return 0.0f;}

    float Window::hidpiScaleGet() const {return 0.0f;}

    SafeAreaInsets Window::safeAreaInsetsGet() const {return {};}

    unsigned int Window::flagsGet() const {return WINDOW_FLAG_NONE;}

    bool Window::flagsSet(unsigned int flags) {return false;}

    unsigned int Window::orientationsGet() const {return ORIENTATION_NONE;}

    bool Window::orientationsSet(unsigned int orientations) {return false;}

    unsigned int Window::orientationGet() const {return ORIENTATION_NONE;}
}
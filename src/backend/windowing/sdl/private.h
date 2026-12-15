#pragma once

#include "../private.h"

#include "ryolib/windowing/windowing.h"

#include <SDL3/SDL.h>
#include <SDL3/SDL_metal.h>

namespace ryo {
    struct InternalApplication {
    };

    struct InternalWindow {
        SDL_Window* sdlWindow = nullptr;
        const char* title = nullptr;
        unsigned int flags = 0;
        unsigned int orientations = ORIENTATION_NONE;
        WindowID id = 0;
        SDL_MetalView metalView = nullptr;
    };

    struct InternalGamepad {
        SDL_Gamepad* sdlGamepad = nullptr;
        int id = -1;
        GamepadType type = PAD_TYPE_UNKNOWN;
    };

    extern bool sdl_initialized;
    extern uint32_t window_count;

    GamepadButton _gamepadGetRyoButton(unsigned char event);
    GamepadType _gamepadGetRyoType(SDL_GamepadType type);
    GamepadAxis _gamepadGetRyoAxis(uint8_t axis);
    KeyCode _keyboardGetRyoKey(SDL_Scancode scancode);
    MouseButton _mouseGetRyoButton(unsigned char button);
    const PlatformCapabilities& _platformGetCapabilities();
    bool _platformGetForcedResolution(unsigned int& outWidth, unsigned int& outHeight);
    float _platformGetContentScale(SDL_Window* sdlWindow);
    bool _platformIsTablet();

    bool _sdlInitialize();
    void _sdlQuit();
}

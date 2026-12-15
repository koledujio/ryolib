#include "../private.h"

#include "SDL3/SDL_error.h"
#include "SDL3/SDL_gamepad.h"
#include "SDL3/SDL_sensor.h"

namespace ryo {
    Gamepad::Gamepad(const Application& app, int id) {
        RYO_ENSURE_VOID(app.valid(), "Invalid application instance provided for gamepad connection");

        SDL_Gamepad* sdlGamepad = SDL_OpenGamepad(id);
        if (!sdlGamepad) {
            errorSet("Failed to open SDL gamepad: %s", SDL_GetError());
            return;
        }

        SDL_GamepadType sdlType = SDL_GetGamepadType(sdlGamepad);

        InternalGamepad* internalGamepad = new InternalGamepad;
        internalGamepad->sdlGamepad = sdlGamepad;

        m_internal = internalGamepad;
        m_internal->type = _gamepadGetRyoType(sdlType);
        m_internal->id = id;
    }

    Gamepad::~Gamepad() {
        if (!m_internal)
            return;

        if (m_internal->sdlGamepad)
            SDL_CloseGamepad(m_internal->sdlGamepad);

        delete m_internal;
    }

    Gamepad::Gamepad(Gamepad&& other) : m_internal(other.m_internal) {
        other.m_internal = nullptr;
    }

    Gamepad& Gamepad::operator=(Gamepad&& other) {
        if (this == &other)
            return *this;

        if (m_internal) {
            if (m_internal->sdlGamepad)
                SDL_CloseGamepad(m_internal->sdlGamepad);

            delete m_internal;
        }

        m_internal = other.m_internal;
        other.m_internal = nullptr;

        return *this;
    }

    bool Gamepad::valid() const {
        return m_internal != nullptr && m_internal->sdlGamepad != nullptr;
    }

    const char* Gamepad::nameGet() const {
        RYO_ENSURE(valid(), "Unknown Gamepad", "Invalid gamepad");

        const char* name = SDL_GetGamepadName(m_internal->sdlGamepad);

        return name ? name : "Unknown Gamepad";
    }

    int Gamepad::idGet() const {
        RYO_ENSURE(valid(), -1, "Invalid gamepad");

        return m_internal->id;
    }

    GamepadType Gamepad::typeGet() const {
        RYO_ENSURE(valid(), PAD_TYPE_UNKNOWN, "Invalid gamepad");

        return m_internal->type;
    }

    bool Gamepad::rumbleSet(uint16_t lowFreq, uint16_t highFreq, uint32_t durationMs) const {
        RYO_ENSURE(valid(), false, "Invalid gamepad");

        if (!SDL_RumbleGamepad(m_internal->sdlGamepad, lowFreq, highFreq, durationMs)) {
            errorSet("Failed to set gamepad rumble: %s", SDL_GetError());
            return false;
        }

        return true;
    }
    
    bool Gamepad::rumbleSetTrigger(uint16_t leftTrigger, uint16_t rightTrigger, uint32_t durationMs) const {
        RYO_ENSURE(valid(), false, "Invalid gamepad");

        if (!SDL_RumbleGamepadTriggers(m_internal->sdlGamepad, leftTrigger, rightTrigger, durationMs)) {
            errorSet("Failed to set gamepad trigger rumble: %s", SDL_GetError());
            return false;
        }

        return true;
    }
}
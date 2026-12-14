#pragma once

#include "application.h"

#include <cstdint>

namespace ryo {
    /**
     * @brief Forward declaration of backend-specific internal implementation struct.
     */
    struct InternalGamepad;

    /**
     * @brief Gamepad types.
     *
     * @see Gamepad
     * @see Event
     */
    enum GamepadType {
        PAD_TYPE_UNKNOWN = 0,         ///< Unrecognized controller.
        PAD_TYPE_XBOX_360,            ///< Xbox 360 controller.
        PAD_TYPE_XBOX_ONE,            ///< Xbox One / Xbox Series S/X controller.
        PAD_TYPE_PS3,                 ///< Playstation 3 controller.
        PAD_TYPE_PS4,                 ///< Playstation 4 controller.
        PAD_TYPE_PS5,                 ///< Playstation 5 controller.
        PAD_TYPE_SWITCH_PRO,          ///< Nintendo Switch Pro Controller.
        PAD_TYPE_SWITCH_JOYCON_LEFT,  ///< Nintendo Switch Left Joy-Con.
        PAD_TYPE_SWITCH_JOYCON_RIGHT, ///< Nintendo Switch Right Joy-Con.
        PAD_TYPE_SWITCH_JOYCON_PAIR,  ///< Nintendo Switch Joy-Con Pair.
        PAD_TYPE_GAMECUBE,            ///< Nintendo Gamecube Controller.
        PAD_TYPE_STEAM                ///< Steam Controller.
    };

    struct Gamepad {
        InternalGamepad* internal = nullptr;

        /**
         * @brief Connects to a gamepad using a gamepad id.
         *
         * @pre The @p app must be valid (@ref Application::valid() == true).
         * @pre The gamepad at the specified id must be available to connect to.
         *
         * @param[in] app Reference to the active @ref Application instance.
         * @param[in] id  Gamepad id of the requested gamepad.
         *
         * @warning Always verify construction success using @ref valid(). In case of failure,
         * call @ref error_get() for error diagnostics and discard the object.
         *
         * @see Application
         * @see ~Gamepad()
         * @see valid()
         * @see error_get()
         */
        Gamepad(const Application& app, int id);

        /**
         * @brief Disconnects from a gamepad.
         *
         * @note If the gamepad is invalid, this function will be safely ignored.
         *
         * @see Gamepad()
         */
        ~Gamepad();

        Gamepad(const Gamepad&) = delete;
        Gamepad& operator=(const Gamepad&) = delete;

        Gamepad(Gamepad&&);
        Gamepad& operator=(Gamepad&&);

        /**
         * @brief Checks if the gamepad is valid and connected.
         *
         * Checks if the gamepad is valid, created and the underlying internal resources are initialized.
         * This function should be called after creating the gamepad object to verify if the creation was
         * successful.
         *
         * @return True if the gamepad is ready to be used, false otherwise.
         *
         * @see Gamepad()
         */
        bool valid() const;

        /**
         * @brief Gets the human-readable product name of the gamepad.
         *
         * @pre The gamepad must be valid (@ref valid() == true).
         *
         * @return Pointer to a UTF8 string (e.g., "DualSense Wireless Controller"),
         * or nullptr if the gamepad is invalid.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see error_get()
         */
        const char* name_get() const;

        /**
         * @brief Gets the gamepad id.
         *
         * @pre The gamepad must be valid (@ref valid() == true).
         *
         * @return Integer ID matching the @ref Event::data::pad::id used to connect to this gamepad,
         * or -1 on failure or if the gamepad is invalid.
         *
         * @note On failure, an error message is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see error_get()
         */
        int id_get() const;

        /**
         * @brief Gets the recognized type/model of the gamepad.
         *
         * @pre The gamepad must be valid (@ref valid() == true).
         *
         * @return @ref GamepadType enum representing the controller hardware layout, or @ref GamepadType::PAD_TYPE_UNKNOWN
         * on failure or if the gamepad is invalid.
         *
         * @see valid()
         * @see GamepadType
         */
        GamepadType type_get() const;

        /**
         * @brief Triggers standard dual-motor haptic rumble vibration.
         *
         * @param[in] lowFreq    Low-frequency (heavy/bass rumble) motor intensity, from 0 to 65535 (0xFFFF).
         * @param[in] highFreq   High-frequency (sharp/light rumble) motor intensity, from 0 to 65535 (0xFFFF).
         * @param[in] durationMs Duration of the rumble vibration in miliseconds.
         *
         * @pre The gamepad must be valid(@ref valid() == true).
         *
         * @return True if the rumble effect was sent successfully, false if unsupported or failed.
         *
         * @note On failure or if the controller lacks rumble motors, an error is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see error_get()
         */
        bool rumble_set(uint16_t lowFreq, uint16_t highFreq, uint32_t durationMs) const;

        /**
         * @brief Triggers independent trigger-motor haptic feedback (impulse triggers).
         *
         * @param[in] leftTrigger  Left trigger motor intensity, from 0 to 65535 (0xFFFF).
         * @param[in] rightTrigger Right trigger motor intensity, from 0 to 65535 (0xFFFF).
         * @param[in] durationMs   Duration of the rumble vibration in miliseconds.
         *
         * @pre The gamepad must be valid(@ref valid() == true).
         *
         * @return True if the trigger rumble was sent successfully, false if unsupported or failed.
         *
         * @note On gamepad controllers without dedicated trigger motors, the average of @ref leftTrigger and @ref rightTrigger
         * will be sent to the standard dual-motor high and low frequency haptic rumble vibration instead.
         *
         * @note On failure or if the controller lacks rumble motors, an error is set and can be retrieved via @ref error_get().
         *
         * @see valid()
         * @see error_get()
         */
        bool rumble_set_trigger(uint16_t leftTrigger, uint16_t rightTrigger, uint32_t durationMs) const;
    };
}
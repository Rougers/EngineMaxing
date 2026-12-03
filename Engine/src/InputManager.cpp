
#include "InputManager.h"

#include <algorithm>
#include <cmath>

namespace EngineMaxing
{
    InputManager::InputManager()
    {
        m_GamepadInitialized =
            SDL_InitSubSystem(SDL_INIT_GAMEPAD);

        m_Keyboard = SDL_GetKeyboardState(nullptr);
    }

    InputManager::~InputManager()
    {
        if (m_Gamepad)
        {
            SDL_CloseGamepad(m_Gamepad);
        }

        if (m_GamepadInitialized)
        {
            SDL_QuitSubSystem(SDL_INIT_GAMEPAD);
        }
    }

    void InputManager::Update()
    {
        m_Keyboard = SDL_GetKeyboardState(nullptr);

        if (!m_GamepadInitialized)
            return;

        // Check disconnected gamepad
        if (m_Gamepad &&
            !SDL_GamepadConnected(m_Gamepad))
        {
            SDL_CloseGamepad(m_Gamepad);
            m_Gamepad = nullptr;
        }

        // Find connected gamepad
        if (!m_Gamepad)
        {
            int count = 0;

            SDL_JoystickID* gamepads =
                SDL_GetGamepads(&count);

            if (gamepads && count > 0)
            {
                m_Gamepad =
                    SDL_OpenGamepad(gamepads[0]);
            }

            SDL_free(gamepads);
        }
    }

    bool InputManager::IsKeyDown(
        SDL_Scancode key) const
    {
        if (!m_Keyboard)
            return false;

        return m_Keyboard[key];
    }

    bool InputManager::IsGamepadButtonDown(
        SDL_GamepadButton button) const
    {
        if (!m_Gamepad)
            return false;

        return SDL_GetGamepadButton(
            m_Gamepad, button
        );
    }

    float InputManager::GetGamepadAxis(
        SDL_GamepadAxis axis) const
    {
        if (!m_Gamepad)
            return 0.0f;

        float value = SDL_GetGamepadAxis(
            m_Gamepad, axis
        ) / 32767.0f;

        value = std::clamp(
            value, -1.0f, 1.0f
        );

        // Analog stick deadzone
        if (std::abs(value) < 0.15f)
            return 0.0f;

        return value;
    }

    float InputManager::GetHorizontal() const
    {
        float value = 0.0f;

        if (IsKeyDown(SDL_SCANCODE_A) ||
            IsKeyDown(SDL_SCANCODE_LEFT) ||
            IsGamepadButtonDown(
                SDL_GAMEPAD_BUTTON_DPAD_LEFT))
        {
            value -= 1.0f;
        }

        if (IsKeyDown(SDL_SCANCODE_D) ||
            IsKeyDown(SDL_SCANCODE_RIGHT) ||
            IsGamepadButtonDown(
                SDL_GAMEPAD_BUTTON_DPAD_RIGHT))
        {
            value += 1.0f;
        }

        value += GetGamepadAxis(
            SDL_GAMEPAD_AXIS_LEFTX
        );

        return std::clamp(
            value, -1.0f, 1.0f
        );
    }

    float InputManager::GetVertical() const
    {
        float value = 0.0f;

        if (IsKeyDown(SDL_SCANCODE_W) ||
            IsKeyDown(SDL_SCANCODE_UP) ||
            IsGamepadButtonDown(
                SDL_GAMEPAD_BUTTON_DPAD_UP))
        {
            value += 1.0f;
        }

        if (IsKeyDown(SDL_SCANCODE_S) ||
            IsKeyDown(SDL_SCANCODE_DOWN) ||
            IsGamepadButtonDown(
                SDL_GAMEPAD_BUTTON_DPAD_DOWN))
        {
            value -= 1.0f;
        }

        value -= GetGamepadAxis(
            SDL_GAMEPAD_AXIS_LEFTY
        );

        return std::clamp(
            value, -1.0f, 1.0f
        );

    }

    bool InputManager::IsFirePressed() const
    {
        return IsKeyDown(SDL_SCANCODE_SPACE) ||
            IsGamepadButtonDown(
                SDL_GAMEPAD_BUTTON_SOUTH
            );
    }

}

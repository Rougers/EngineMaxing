
#pragma once

#include <SDL3/SDL.h>

namespace EngineMaxing
{
    class InputManager
    {
    public:

        InputManager();
        ~InputManager();

        InputManager(const InputManager&) = delete;
        InputManager& operator=(const InputManager&) = delete;

        void Update();

        bool IsKeyDown(SDL_Scancode key) const;

        bool IsGamepadButtonDown(
            SDL_GamepadButton button
        ) const;

        float GetGamepadAxis(
            SDL_GamepadAxis axis
        ) const;

        float GetHorizontal() const;
        float GetVertical() const;

        bool IsFirePressed() const;

    private:

        const bool* m_Keyboard = nullptr;

        SDL_Gamepad* m_Gamepad = nullptr;

        bool m_GamepadInitialized = false;
    };
}

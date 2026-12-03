#pragma once

#include <SDL3/SDL.h>

namespace EngineMaxing
{
    class Window
    {
    public:
        Window() = default;
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        bool Initialize(const char* title, int width, int height);

        void PollEvents();
        void SwapBuffers();
        void Shutdown();

        bool IsRunning() const;

    private:
        SDL_Window* m_Window = nullptr;
        SDL_GLContext m_Context = nullptr;

        bool m_Running = false;
        bool m_SDLInitialized = false;
    };
}
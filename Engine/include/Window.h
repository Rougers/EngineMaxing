
#pragma once

#include <SDL3/SDL.h>

namespace EngineMaxing
{
    class Window
    {
    public:
        Window();
        ~Window();

        Window(const Window&) = delete;
        Window& operator=(const Window&) = delete;

        bool Initialize(const char* title, int width, int height);

        void PollEvents();
        void SwapBuffers();
        void Shutdown();

        bool IsRunning() const;

    private:
        SDL_Window* m_Window;
        SDL_GLContext m_Context;

        bool m_Running;
        bool m_SDLInitialized;
    };
}

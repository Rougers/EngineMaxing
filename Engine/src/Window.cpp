
#include "Window.h"

#include <glad/glad.h>
#include <iostream>

namespace EngineMaxing
{
    Window::Window()
        : m_Window(nullptr),
        m_Context(nullptr),
        m_Running(false),
        m_SDLInitialized(false)
    {
    }

    Window::~Window()
    {
        Shutdown();
    }

    bool Window::Initialize(
        const char* title,
        int width,
        int height)
    {
        // Initialize SDL
        if (!SDL_Init(SDL_INIT_VIDEO))
        {
            std::cerr << SDL_GetError() << std::endl;
            return false;
        }

        m_SDLInitialized = true;

        // Configure OpenGL
        SDL_GL_SetAttribute(
            SDL_GL_CONTEXT_MAJOR_VERSION, 3);

        SDL_GL_SetAttribute(
            SDL_GL_CONTEXT_MINOR_VERSION, 3);

        SDL_GL_SetAttribute(
            SDL_GL_CONTEXT_PROFILE_MASK,
            SDL_GL_CONTEXT_PROFILE_CORE);

        // Create window
        m_Window = SDL_CreateWindow(
            title,
            width,
            height,
            SDL_WINDOW_OPENGL
        );

        if (!m_Window)
        {
            std::cerr << SDL_GetError() << std::endl;
            Shutdown();
            return false;
        }

        // Create OpenGL context
        m_Context = SDL_GL_CreateContext(m_Window);

        if (!m_Context)
        {
            std::cerr << SDL_GetError() << std::endl;
            Shutdown();
            return false;
        }

        // Initialize GLAD
        if (!gladLoadGLLoader(
            (GLADloadproc)SDL_GL_GetProcAddress))
        {
            std::cerr << "Failed to initialize GLAD"
                << std::endl;

            Shutdown();
            return false;
        }

        int pixelWidth, pixelHeight;

        SDL_GetWindowSizeInPixels(
            m_Window, &pixelWidth, &pixelHeight);

        glViewport(0, 0, pixelWidth, pixelHeight);

        // Enable VSync
        SDL_GL_SetSwapInterval(1);

        m_Running = true;

        std::cout << "EngineMaxing initialized!"
            << std::endl;

        std::cout << "OpenGL Version: "
            << glGetString(GL_VERSION)
            << std::endl;

        return true;
    }

    void Window::PollEvents()
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                m_Running = false;
            }
        }
    }

    void Window::SwapBuffers()
    {
        SDL_GL_SwapWindow(m_Window);
    }

    bool Window::IsRunning() const
    {
        return m_Running;
    }

    void Window::Shutdown()
    {
        m_Running = false;

        if (m_Context)
        {
            SDL_GL_DestroyContext(m_Context);
            m_Context = nullptr;
        }

        if (m_Window)
        {
            SDL_DestroyWindow(m_Window);
            m_Window = nullptr;
        }

        if (m_SDLInitialized)
        {
            SDL_Quit();
            m_SDLInitialized = false;
        }
    }
}

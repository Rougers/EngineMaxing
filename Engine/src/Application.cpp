#include "Application.h"

#include <algorithm>
#include <iostream>

namespace EngineMaxing
{
    // Constructor

    Application::Application(
        const char* title,
        int width,
        int height
    )
        : m_Renderer(m_Resources),
        m_Title(title),
        m_Width(width),
        m_Height(height)
    {
    }

    // Run application

    int Application::Run()
    {
        if (m_HasRun)
            return 1;

        m_HasRun = true;

        // Initialize window

        if (!m_Window.Initialize(
            m_Title.c_str(),
            m_Width,
            m_Height
        ))
        {
            std::cerr
                << "Window initialization failed!"
                << std::endl;

            return 1;
        }

        // Initialize renderer

        if (!m_Renderer.Initialize(
            m_Width,
            m_Height
        ))
        {
            std::cerr
                << "Renderer initialization failed!"
                << std::endl;

            return 1;
        }

        // Initialize input

        m_Input =
            std::make_unique<InputManager>();

        // Initialize game

        if (!OnCreate())
        {
            std::cerr
                << "Game initialization failed!"
                << std::endl;

            OnDestroy();

            return 1;
        }

        Time time;

        std::cout
            << "Application started!"
            << std::endl;

        // Game Loop

        while (m_Window.IsRunning())
        {
            // Update time

            time.Update();

            float deltaTime = std::clamp(
                time.GetDeltaTime(),
                0.0f,
                0.25f
            );

            // Process events

            m_Window.PollEvents();

            if (!m_Window.IsRunning())
                break;

            // Update input

            m_Input->Update();

            // Update game

            OnUpdate(deltaTime);

            // Clear screen

            m_Renderer.Clear(
                0.0f,
                0.0f,
                0.0f,
                1.0f
            );

            // Render game

            OnRender(m_Renderer);

            // Present frame

            m_Window.SwapBuffers();
        }

        // Shutdown game

        OnDestroy();

        std::cout
            << "Application closed!"
            << std::endl;

        return 0;
    }

    // Get ResourceManager

    ResourceManager&
        Application::GetResources()
    {
        return m_Resources;
    }

    // Get InputManager

    InputManager&
        Application::GetInput()
    {
        return *m_Input;
    }

    // Get Renderer

    Renderer&
        Application::GetRenderer()
    {
        return m_Renderer;
    }

    // Get window width

    int Application::GetWidth() const
    {
        return m_Width;
    }

    // Get window height

    int Application::GetHeight() const
    {
        return m_Height;
    }
}
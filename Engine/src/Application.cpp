#include "Application.h"

#include <algorithm>
#include <iostream>

namespace EngineMaxing
{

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


    int Application::Run()
    {
        if (m_HasRun)
            return 1;

        m_HasRun = true;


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


        m_Input =
            std::make_unique<InputManager>();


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


        while (m_Window.IsRunning())
        {

            time.Update();

            float deltaTime = std::clamp(
                time.GetDeltaTime(),
                0.0f,
                0.25f
            );


            m_Window.PollEvents();

            if (!m_Window.IsRunning())
                break;


            m_Input->Update();


            OnUpdate(deltaTime);


            m_Renderer.Clear(
                0.0f,
                0.0f,
                0.0f,
                1.0f
            );


            OnRender(m_Renderer);


            m_Window.SwapBuffers();
        }


        OnDestroy();

        std::cout
            << "Application closed!"
            << std::endl;

        return 0;
    }


    ResourceManager&
        Application::GetResources()
    {
        return m_Resources;
    }

    InputManager&
        Application::GetInput()
    {
        return *m_Input;
    }

    Renderer&
        Application::GetRenderer()
    {
        return m_Renderer;
    }

    int Application::GetWidth() const
    {
        return m_Width;
    }


    int Application::GetHeight() const
    {
        return m_Height;
    }
}
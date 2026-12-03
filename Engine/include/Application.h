#pragma once

#include "Window.h"
#include "Renderer2D.h"
#include "ResourceManager.h"
#include "InputManager.h"
#include "EngineTime.h"

#include <memory>

namespace EngineMaxing
{
    class Application
    {
    public:

        Application(
            const char* title,
            int width,
            int height
        );

        virtual ~Application() = default;

        Application(const Application&) = delete;

        Application& operator=(
            const Application&
            ) = delete;

        int Run();

    protected:

        virtual bool OnCreate() = 0;

        virtual void OnUpdate(
            float deltaTime
        ) = 0;

        virtual void OnRender(
            Renderer& renderer
        ) = 0;

        virtual void OnDestroy() = 0;

        ResourceManager& GetResources();

        InputManager& GetInput();

        Renderer& GetRenderer();

        int GetWidth() const;

        int GetHeight() const;

    private:

        Window m_Window;

        ResourceManager m_Resources;

        Renderer2D m_Renderer;

        std::unique_ptr<InputManager> m_Input;

        const std::string m_Title;

        int m_Width;
        int m_Height;

        bool m_HasRun = false;
    };
}
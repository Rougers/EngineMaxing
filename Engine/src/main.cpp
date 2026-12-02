
#include "Window.h"
#include "Renderer2D.h"
#include "EngineTime.h"
#include "InputManager.h"
#include "ResourceManager.h"
#include "Level.h"
#include "Player.h"
#include "ParallaxBackground.h"
#include "PhysicsWorld.h"
#include "TestObstacle.h"
#include "Renderer.h"

#include <SDL3/SDL_main.h>

#include <memory>
#include <iostream>

int main(int argc, char* argv[])
{
    const int width = 1280;
    const int height = 720;

    EngineMaxing::Window window;

    if (!window.Initialize(
        "EngineMaxing", width, height))
    {
        return 1;
    }

    EngineMaxing::Renderer2D renderer;

    if (!renderer.Initialize(width, height))
    {
        return 1;
    }

    EngineMaxing::ResourceManager resources;

    // Load textures
    auto ship = resources.LoadTexture(
        ASSETS_PATH "/Textures/ship.png"
    );

    auto backgroundTexture = resources.LoadTexture(
        ASSETS_PATH "/Textures/background.png"
    );

    auto foregroundTexture = resources.LoadTexture(
        ASSETS_PATH "/Textures/foreground.png"
    );

    if (!ship || !backgroundTexture || !foregroundTexture)
    {
        std::cerr << "Failed to load textures"
            << std::endl;

        std::cin.get();

        return 1;
    }

    EngineMaxing::InputManager input;
    EngineMaxing::Time time;

    // Physics World
    EngineMaxing::PhysicsWorld physics;

    if (!b2World_IsValid(physics.GetWorldID()))
    {
        std::cerr << "Failed to initialize physics"
            << std::endl;

        return 1;
    }

    // Parallax Background
    EngineMaxing::ParallaxBackground background(
        width,
        height
    );

    background.AddLayer(
        backgroundTexture,
        30.0f
    );

    background.AddLayer(
        foregroundTexture,
        100.0f
    );

    // Create Level
    EngineMaxing::Level level;

    level.AddActor(
        std::make_unique<Player>(
            ship,
            input,
            physics,
            width,
            height
        )
    );

    level.AddActor(
        std::make_unique<TestObstacle>(
            physics,
            640.0f,
            360.0f
        )
    );

    // Game Loop
    while (window.IsRunning())
    {
        time.Update();

        float deltaTime = time.GetDeltaTime();

        window.PollEvents();

        if (!window.IsRunning())
            break;

        input.Update();

        // Update
        background.Update(deltaTime);
        level.Update(deltaTime);

        // Physics Update
        physics.Update(deltaTime);

        // Render
        renderer.Clear(
            0.1f, 0.15f, 0.2f, 1.0f
        );

        EngineMaxing::Renderer& renderInterface = renderer;

        background.Render(renderInterface);

        level.Render(renderInterface);

        window.SwapBuffers();
    }

    return 0;
}

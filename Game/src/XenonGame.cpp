#include "XenonGame.h"
#include "Player.h"
#include "Renderer.h"

#include <iostream>
#include <utility>

XenonGame::XenonGame()
    : EngineMaxing::Application(
        "EngineMaxing - Xenon 2000",
        1280,
        720
    )
{
}

bool XenonGame::OnCreate()
{
    auto& resources = GetResources();
    auto& input = GetInput();

    const int width = GetWidth();
    const int height = GetHeight();


    auto ship = resources.LoadTexture(
        ASSETS_PATH "/Textures/ship.png"
    );

    auto backgroundTexture = resources.LoadTexture(
        ASSETS_PATH "/Textures/background.png"
    );

    auto foregroundTexture = resources.LoadTexture(
        ASSETS_PATH "/Textures/foreground.png"
    );

    auto missileTexture = resources.LoadTexture(
        ASSETS_PATH "/Textures/missile.bmp"
    );

    auto lonerTexture = resources.LoadTexture(
        ASSETS_PATH "/Textures/LonerA.bmp"
    );

    auto explosionTexture = resources.LoadTexture(
        ASSETS_PATH "/Textures/explode64.bmp"
    );

    auto enemyProjectileTexture = resources.LoadTexture(
        ASSETS_PATH "/Textures/EnWeap6.bmp"
    );

    auto rusherTexture = resources.LoadTexture(
        ASSETS_PATH "/Textures/rusher.bmp"
    );


    if (!ship ||
        !backgroundTexture ||
        !foregroundTexture ||
        !missileTexture ||
        !lonerTexture ||
        !explosionTexture ||
        !enemyProjectileTexture ||
        !rusherTexture)
    {
        std::cerr
            << "Failed to load game textures!"
            << std::endl;

        return false;
    }


    m_Physics =
        std::make_unique<EngineMaxing::PhysicsWorld>();

    if (!m_Physics->IsValid())
    {
        std::cerr
            << "Failed to initialize physics!"
            << std::endl;

        return false;
    }


    m_Background =
        std::make_unique<EngineMaxing::ParallaxBackground>(
            width,
            height
        );

    m_Background->AddLayer(
        backgroundTexture,
        30.0f
    );

    m_Background->AddLayer(
        foregroundTexture,
        100.0f
    );


    m_Level =
        std::make_unique<EngineMaxing::Level>();

    auto player = std::make_unique<Player>(
        ship,
        input,
        *m_Physics,
        width,
        height
    );

    player->ConfigureShooting(
        *m_Level,
        *m_Physics,
        missileTexture
    );

    player->ConfigureExplosion(
        explosionTexture
    );

    Player* playerReference = player.get();

    m_Level->AddActor(std::move(player));


    m_EnemySpawner = std::make_unique<EnemySpawner>(
        *m_Level,
        *m_Physics,
        *playerReference,
        lonerTexture,
        rusherTexture,
        explosionTexture,
        enemyProjectileTexture,
        width,
        height
    );

    std::cout
        << "XenonGame initialized!"
        << std::endl;

    return true;
}

void XenonGame::OnUpdate(float deltaTime)
{
    m_Background->Update(deltaTime);

    m_EnemySpawner->Update(deltaTime);

    m_Level->Update(deltaTime);

    m_Physics->Update(deltaTime);
}

void XenonGame::OnRender(
    EngineMaxing::Renderer& renderer
)
{
    m_Background->Render(renderer);

    m_Level->Render(renderer);
}

void XenonGame::OnDestroy()
{
    m_EnemySpawner.reset();

    m_Level.reset();

    m_Background.reset();

    m_Physics.reset();

    std::cout
        << "XenonGame destroyed!"
        << std::endl;
}
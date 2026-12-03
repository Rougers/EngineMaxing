#include "EnemySpawner.h"
#include "Player.h"
#include "Loner.h"
#include "Rusher.h"

#include <iostream>

EnemySpawner::EnemySpawner(
    EngineMaxing::Level& level,
    EngineMaxing::PhysicsWorld& physics,
    Player& player,
    std::shared_ptr<EngineMaxing::Texture2D> lonerTexture,
    std::shared_ptr<EngineMaxing::Texture2D> rusherTexture,
    std::shared_ptr<EngineMaxing::Texture2D> explosionTexture,
    std::shared_ptr<EngineMaxing::Texture2D> projectileTexture,
    int screenWidth,
    int screenHeight
)
    : m_Level(level),
    m_Physics(physics),
    m_Player(&player),
    m_PlayerLifetime(player.GetLifetimeToken()),
    m_LonerTexture(lonerTexture),
    m_RusherTexture(rusherTexture),
    m_ExplosionTexture(explosionTexture),
    m_ProjectileTexture(projectileTexture),
    m_ScreenWidth(screenWidth),
    m_ScreenHeight(screenHeight),
    m_RandomGenerator(std::random_device{}())
{
}

void EnemySpawner::Update(float deltaTime)
{

    if (m_PlayerLifetime.expired())
        return;

    if (!m_Player || m_Player->IsDestroyed())
        return;


    m_LonerTimer += deltaTime;
    m_RusherTimer += deltaTime;


    if (m_LonerTimer >= m_LonerInterval)
    {
        SpawnLoner();

        m_LonerTimer -= m_LonerInterval;
    }


    if (m_RusherTimer >= m_RusherInterval)
    {
        SpawnRusher();

        m_RusherTimer -= m_RusherInterval;
    }
}

void EnemySpawner::SpawnLoner()
{
    std::uniform_real_distribution<float> distribution(
        m_ScreenHeight * 0.60f,
        m_ScreenHeight * 0.90f
    );

    float randomY = distribution(m_RandomGenerator);

    std::cout << "[Spawner] Loner Y: "
        << randomY << std::endl;

    auto loner = std::make_unique<Loner>(
        m_LonerTexture,
        m_Physics,
        -32.0f,
        randomY,
        m_ScreenWidth
    );

    loner->ConfigureExplosion(
        m_Level,
        m_ExplosionTexture
    );

    loner->ConfigureShooting(
        m_Physics,
        *m_Player,
        m_ProjectileTexture,
        m_ScreenHeight
    );

    m_Level.AddActor(std::move(loner));
}

void EnemySpawner::SpawnRusher()
{
    std::uniform_real_distribution<float> distribution(
        32.0f,
        m_ScreenWidth - 32.0f
    );

    float randomX = distribution(m_RandomGenerator);

    std::cout << "[Spawner] Rusher X: "
        << randomX << std::endl;

    auto rusher = std::make_unique<Rusher>(
        m_RusherTexture,
        m_Physics,
        randomX,
        m_ScreenHeight + 16.0f
    );

    rusher->ConfigureExplosion(
        m_Level,
        m_ExplosionTexture
    );

    m_Level.AddActor(std::move(rusher));
}
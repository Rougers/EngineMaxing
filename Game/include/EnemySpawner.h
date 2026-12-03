#pragma once

#include "Level.h"
#include "PhysicsWorld.h"
#include "Texture2D.h"

#include <memory>
#include <random>

class Player;

class EnemySpawner
{
public:
    EnemySpawner(
        EngineMaxing::Level& level,
        EngineMaxing::PhysicsWorld& physics,
        Player& player,
        std::shared_ptr<EngineMaxing::Texture2D> lonerTexture,
        std::shared_ptr<EngineMaxing::Texture2D> rusherTexture,
        std::shared_ptr<EngineMaxing::Texture2D> explosionTexture,
        std::shared_ptr<EngineMaxing::Texture2D> projectileTexture,
        int screenWidth,
        int screenHeight
    );

    void Update(float deltaTime);

private:
    void SpawnLoner();
    void SpawnRusher();

    EngineMaxing::Level& m_Level;
    EngineMaxing::PhysicsWorld& m_Physics;

    Player* m_Player;
    std::weak_ptr<bool> m_PlayerLifetime;

    std::shared_ptr<EngineMaxing::Texture2D> m_LonerTexture;
    std::shared_ptr<EngineMaxing::Texture2D> m_RusherTexture;
    std::shared_ptr<EngineMaxing::Texture2D> m_ExplosionTexture;
    std::shared_ptr<EngineMaxing::Texture2D> m_ProjectileTexture;

    int m_ScreenWidth;
    int m_ScreenHeight;

    float m_LonerInterval = 5.0f;
    float m_RusherInterval = 3.0f;

    float m_LonerTimer = m_LonerInterval;
    float m_RusherTimer = m_RusherInterval;

    std::mt19937 m_RandomGenerator;
};
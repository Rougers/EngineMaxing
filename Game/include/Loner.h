#pragma once

#include "Actor.h"
#include "Texture2D.h"
#include "Animation.h"
#include "PhysicsWorld.h"
#include "PhysicsBody.h"
#include "Collider.h"
#include "Level.h"

#include <memory>

class Player;

class Loner : public EngineMaxing::Actor
{
public:

    Loner(
        std::shared_ptr<EngineMaxing::Texture2D> texture,
        EngineMaxing::PhysicsWorld& physics,
        float x,
        float y,
        int screenWidth
    );

    void ConfigureExplosion(
        EngineMaxing::Level& level,
        std::shared_ptr<EngineMaxing::Texture2D> explosionTexture
    );

    void ConfigureShooting(
        EngineMaxing::PhysicsWorld& physics,
        Player& player,
        std::shared_ptr<EngineMaxing::Texture2D> projectileTexture,
        int screenHeight
    );

    void Explode();

    void Update(float deltaTime) override;

    void Render(
        EngineMaxing::Renderer& renderer
    ) override;

private:

    std::shared_ptr<EngineMaxing::Texture2D> m_Texture;

    EngineMaxing::Animation m_Animation;

    EngineMaxing::PhysicsBody m_Body;

    EngineMaxing::Collider m_Collider;

    float m_Speed = 150.0f;

    int m_ScreenWidth;
    int m_ScreenHeight = 0;

    EngineMaxing::Level* m_Level = nullptr;

    EngineMaxing::PhysicsWorld* m_Physics = nullptr;

    Player* m_Player = nullptr;

    std::weak_ptr<bool> m_PlayerLifetime;

    std::shared_ptr<EngineMaxing::Texture2D>
        m_ExplosionTexture;

    std::shared_ptr<EngineMaxing::Texture2D>
        m_ProjectileTexture;

    float m_FireTimer = 0.0f;

    float m_FireInterval = 2.0f;

    void Shoot();
};
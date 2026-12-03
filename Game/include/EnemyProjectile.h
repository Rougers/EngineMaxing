#pragma once

#include "Actor.h"
#include "Texture2D.h"
#include "Animation.h"
#include "PhysicsWorld.h"
#include "PhysicsBody.h"
#include "Collider.h"

#include <memory>

class EnemyProjectile : public EngineMaxing::Actor
{
public:

    EnemyProjectile(
        std::shared_ptr<EngineMaxing::Texture2D> texture,
        EngineMaxing::PhysicsWorld& physics,
        float x,
        float y,
        float targetX,
        float targetY,
        int screenWidth,
        int screenHeight
    );

    void Update(float deltaTime) override;

    void Render(
        EngineMaxing::Renderer& renderer
    ) override;

    void OnCollisionEnter(
        EngineMaxing::Actor& other
    ) override;

private:

    std::shared_ptr<EngineMaxing::Texture2D> m_Texture;

    EngineMaxing::Animation m_Animation;

    EngineMaxing::PhysicsBody m_Body;

    EngineMaxing::Collider m_Collider;

    float m_Speed = 250.0f;

    float m_DirectionX = 0.0f;
    float m_DirectionY = -1.0f;

    int m_ScreenWidth;
    int m_ScreenHeight;
};
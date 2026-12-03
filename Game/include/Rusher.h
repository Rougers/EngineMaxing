#pragma once

#include "Enemy.h"
#include "Texture2D.h"
#include "Animation.h"
#include "PhysicsWorld.h"
#include "PhysicsBody.h"
#include "Collider.h"

#include <memory>

class Rusher : public Enemy
{
public:

    Rusher(
        std::shared_ptr<EngineMaxing::Texture2D> texture,
        EngineMaxing::PhysicsWorld& physics,
        float x,
        float y
    );

    void Update(float deltaTime) override;

    void Render(
        EngineMaxing::Renderer& renderer
    ) override;

private:

    std::shared_ptr<EngineMaxing::Texture2D> m_Texture;

    EngineMaxing::Animation m_Animation;

    EngineMaxing::PhysicsBody m_Body;

    EngineMaxing::Collider m_Collider;

    float m_Speed = 250.0f;
};
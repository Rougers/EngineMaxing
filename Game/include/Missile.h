#pragma once

#include "Actor.h"
#include "Texture2D.h"
#include "Animation.h"
#include "PhysicsBody.h"
#include "PhysicsWorld.h"
#include "Collider.h"

#include <memory>

class Missile : public EngineMaxing::Actor
{
public:

    Missile(
        std::shared_ptr<EngineMaxing::Texture2D> texture,
        EngineMaxing::PhysicsWorld& physics,
        float x,
        float y,
        int screenHeight,
        int frameWidth,
        int frameHeight,
        int frameCount
    );

    ~Missile() override = default;

    void Update(float deltaTime) override;

    void Render(
        EngineMaxing::Renderer& renderer
    ) override;

    void OnCollisionEnter(
        EngineMaxing::Actor& other
    ) override;

private:

    std::shared_ptr<EngineMaxing::Texture2D>
        m_Texture;

    EngineMaxing::Animation m_Animation;

    EngineMaxing::PhysicsBody m_Body;

    EngineMaxing::Collider m_Collider;

    float m_Speed = 800.0f;

    int m_ScreenHeight;

    int m_FrameWidth;

    int m_FrameHeight;
};
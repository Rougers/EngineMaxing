
#pragma once

#include "Actor.h"
#include "Texture2D.h"
#include "InputManager.h"
#include "Animation.h"
#include "PhysicsWorld.h"
#include "PhysicsBody.h"
#include "Collider.h"

#include <memory>

class Player : public EngineMaxing::Actor
{
public:

    Player(
        std::shared_ptr<EngineMaxing::Texture2D> texture,
        EngineMaxing::InputManager& input,
        EngineMaxing::PhysicsWorld& physics,
        int screenWidth,
        int screenHeight
    );

    void Update(float deltaTime) override;

    void Render(EngineMaxing::Renderer& renderer) override;

    void OnCollisionEnter(
        EngineMaxing::Actor& other
    ) override;

    void OnCollisionExit(
        EngineMaxing::Actor& other
    ) override;

private:

    std::shared_ptr<EngineMaxing::Texture2D> m_Texture;

    EngineMaxing::InputManager& m_Input;

    EngineMaxing::Animation m_Animation;

    EngineMaxing::PhysicsBody m_Body;

    EngineMaxing::Collider m_Collider;

    float m_Speed = 300.0f;

    int m_TargetFrame = 3;

    int m_ScreenWidth;
    int m_ScreenHeight;
};

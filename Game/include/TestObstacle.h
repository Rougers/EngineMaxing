#pragma once

#include "Actor.h"
#include "PhysicsWorld.h"
#include "PhysicsBody.h"
#include "Collider.h"

class TestObstacle : public EngineMaxing::Actor
{
public:

    TestObstacle(
        EngineMaxing::PhysicsWorld& physics,
        float x,
        float y
    );

    void Update(float deltaTime) override;

    void Render(
        EngineMaxing::Renderer& renderer
    ) override;

    void OnCollisionEnter(
        EngineMaxing::Actor& other
    ) override;

    void OnCollisionExit(
        EngineMaxing::Actor& other
    ) override;

private:

    EngineMaxing::PhysicsBody m_Body;
    EngineMaxing::Collider m_Collider;
};
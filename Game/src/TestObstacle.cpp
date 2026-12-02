#include "TestObstacle.h"
#include "Renderer.h"

#include <iostream>

TestObstacle::TestObstacle(
    EngineMaxing::PhysicsWorld& physics,
    float x,
    float y
)
    : m_Body(physics, x, y, b2_staticBody),
    m_Collider(m_Body, 100.0f, 100.0f, false)
{
    m_X = x;
    m_Y = y;

    m_Width = 100.0f;
    m_Height = 100.0f;

    m_Body.SetOwner(this);
}

void TestObstacle::Update(float deltaTime)
{
}

void TestObstacle::Render(
    EngineMaxing::Renderer& renderer
)
{
    renderer.DrawRectangle(
        m_X,
        m_Y,
        m_Width,
        m_Height,
        0.0f,
        1.0f,
        0.0f,
        0.0f,
        1.0f
    );
}

void TestObstacle::OnCollisionEnter(
    EngineMaxing::Actor& other
)
{
    std::cout << "[Obstacle] Collision started!"
        << std::endl;
}

void TestObstacle::OnCollisionExit(
    EngineMaxing::Actor& other
)
{
    std::cout << "[Obstacle] Collision ended!"
        << std::endl;
}
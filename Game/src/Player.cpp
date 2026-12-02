#include "Player.h"
#include "Renderer.h"

#include <algorithm>
#include <cmath>
#include <iostream>

Player::Player(
    std::shared_ptr<EngineMaxing::Texture2D> texture,
    EngineMaxing::InputManager& input,
    EngineMaxing::PhysicsWorld& physics,
    int screenWidth,
    int screenHeight
)
    : m_Texture(texture),
    m_Input(input),
    m_Body(
        physics,
        screenWidth / 2.0f,
        100.0f
    ),
    m_Collider(
        m_Body,
        48.0f,
        48.0f,
        true
    ),
    m_ScreenWidth(screenWidth),
    m_ScreenHeight(screenHeight)
{
    m_X = screenWidth / 2.0f;
    m_Y = 100.0f;

    m_Width = 64.0f;
    m_Height = 64.0f;

    m_Animation.SetFrame(3);

    m_Body.SetOwner(this);
}

void Player::Update(float deltaTime)
{
    float moveX = m_Input.GetHorizontal();
    float moveY = m_Input.GetVertical();

    float length = std::sqrt(
        moveX * moveX + moveY * moveY
    );

    if (length > 1.0f)
    {
        moveX /= length;
        moveY /= length;
    }

    m_X += moveX * m_Speed * deltaTime;
    m_Y += moveY * m_Speed * deltaTime;

    m_X = std::clamp(
        m_X,
        m_Width / 2.0f,
        m_ScreenWidth - m_Width / 2.0f
    );

    m_Y = std::clamp(
        m_Y,
        m_Height / 2.0f,
        m_ScreenHeight - m_Height / 2.0f
    );

    m_Body.SetPosition(m_X, m_Y);

    int targetFrame = 3;

    if (moveX < -0.1f)
        targetFrame = 0;

    else if (moveX > 0.1f)
        targetFrame = 6;

    if (targetFrame != m_TargetFrame)
    {
        m_TargetFrame = targetFrame;

        m_Animation.PlayTo(
            m_TargetFrame,
            0.05f
        );
    }

    m_Animation.Update(deltaTime);
}

void Player::Render(
    EngineMaxing::Renderer& renderer
)
{
    if (!m_Texture)
        return;

    renderer.DrawSprite(
        *m_Texture,
        m_X,
        m_Y,
        m_Width,
        m_Height,
        m_Rotation,
        m_Animation.GetCurrentFrame(),
        64,
        64
    );

    // Debug collider
    renderer.DrawRectangle(
        m_Body.GetX(),
        m_Body.GetY(),
        48.0f,
        48.0f,
        0.0f,
        0.0f,
        1.0f,
        0.0f,
        0.25f
    );
}

void Player::OnCollisionEnter(
    EngineMaxing::Actor& other
)
{
    std::cout << "[Player] Collision started!"
        << std::endl;
}

void Player::OnCollisionExit(
    EngineMaxing::Actor& other
)
{
    std::cout << "[Player] Collision ended!"
        << std::endl;
}
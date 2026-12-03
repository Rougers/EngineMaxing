#include "Missile.h"
#include "Renderer.h"
#include "Loner.h"

#include <vector>

// Constructor

Missile::Missile(
    std::shared_ptr<EngineMaxing::Texture2D> texture,
    EngineMaxing::PhysicsWorld& physics,
    float x,
    float y,
    int screenHeight,
    int frameWidth,
    int frameHeight,
    int frameCount
)
    : m_Texture(texture),
    m_Body(physics, x, y),
    m_Collider(
        m_Body,
        12.0f,
        24.0f,
        true
    ),
    m_ScreenHeight(screenHeight),
    m_FrameWidth(frameWidth),
    m_FrameHeight(frameHeight)
{
    m_X = x;
    m_Y = y;

    m_Width = 16.0f;
    m_Height = 32.0f;

    m_Body.SetOwner(this);

    // Create animation frames

    std::vector<int> frames;

    for (int i = 0; i < frameCount; i++)
    {
        frames.push_back(i);
    }

    m_Animation.Play(
        frames,
        0.08f,
        true
    );
}

// Update missile

void Missile::Update(float deltaTime)
{
    // Move upwards

    m_Y += m_Speed * deltaTime;

    // Update physics body

    m_Body.SetPosition(m_X, m_Y);

    // Update animation

    m_Animation.Update(deltaTime);

    // Destroy missile outside screen

    if (m_Y - m_Height / 2.0f > m_ScreenHeight)
    {
        Destroy();
    }
}

// Render missile

void Missile::Render(
    EngineMaxing::Renderer& renderer
)
{
    if (!m_Texture || !m_Texture->IsValid())
        return;

    renderer.DrawSprite(
        *m_Texture,
        m_X,
        m_Y,
        m_Width,
        m_Height,
        m_Rotation,
        m_Animation.GetCurrentFrame(),
        m_FrameWidth,
        m_FrameHeight
    );

    // Debug collider

    renderer.DrawRectangle(
        m_X,
        m_Y,
        12.0f,
        24.0f,
        0.0f,
        0.0f,
        1.0f,
        0.0f,
        0.25f
    );


}

void Missile::OnCollisionEnter(
    EngineMaxing::Actor& other
)
{
    if (IsDestroyed() || other.IsDestroyed())
        return;

    Loner* loner = dynamic_cast<Loner*>(&other);

    if (loner != nullptr)
    {
        loner->Explode();

        Destroy();
    }
}
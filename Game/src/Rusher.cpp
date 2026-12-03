#include "Rusher.h"
#include "Renderer.h"

#include <vector>

Rusher::Rusher(
    std::shared_ptr<EngineMaxing::Texture2D> texture,
    EngineMaxing::PhysicsWorld& physics,
    float x,
    float y
)
    : m_Texture(texture),
    m_Body(physics, x, y),
    m_Collider(
        m_Body,
        48.0f,
        28.0f,
        true
    )
{
    m_X = x;
    m_Y = y;

    m_Width = 64.0f;
    m_Height = 32.0f;

    m_Body.SetOwner(this);

    // Initialize animation

    std::vector<int> frames;

    for (int i = 0; i < 24; i++)
    {
        frames.push_back(i);
    }

    m_Animation.Play(
        frames,
        0.08f,
        true
    );
}

void Rusher::Update(float deltaTime)
{
    // Vertical movement

    m_Y -= m_Speed * deltaTime;

    // Update physics

    m_Body.SetPosition(m_X, m_Y);

    // Update animation

    m_Animation.Update(deltaTime);

    // Destroy outside the screen

    if (m_Y + m_Height / 2.0f < 0.0f)
    {
        Destroy();
    }
}

void Rusher::Render(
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
        64,
        32
    );

    // Debug collider

    renderer.DrawRectangle(
        m_X,
        m_Y,
        48.0f,
        28.0f,
        0.0f,
        1.0f,
        0.0f,
        0.0f,
        0.25f
    );
}
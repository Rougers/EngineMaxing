#include "Loner.h"
#include "Renderer.h"
#include "Explosion.h"

#include <vector>

Loner::Loner(
    std::shared_ptr<EngineMaxing::Texture2D> texture,
    EngineMaxing::PhysicsWorld& physics,
    float x,
    float y,
    int screenWidth
)
    : m_Texture(texture),
    m_Body(physics, x, y),
    m_Collider(
        m_Body,
        48.0f,
        48.0f,
        true
    ),
    m_ScreenWidth(screenWidth)
{
    m_X = x;
    m_Y = y;

    m_Width = 64.0f;
    m_Height = 64.0f;

    m_Body.SetOwner(this);

    std::vector<int> frames;

    for (int i = 0; i < 16; i++)
    {
        frames.push_back(i);
    }

    m_Animation.Play(
        frames,
        0.08f,
        true
    );
}

void Loner::Update(float deltaTime)
{
    // Horizontal movement

    m_X += m_Speed * deltaTime;

    // Update physics body

    m_Body.SetPosition(m_X, m_Y);

    // Update animation

    m_Animation.Update(deltaTime);

    // Destroy when outside the screen

    if (m_X - m_Width / 2.0f > m_ScreenWidth)
    {
        Destroy();
    }
}

void Loner::Render(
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
        64
    );

    // Debug collider

    renderer.DrawRectangle(
        m_X,
        m_Y,
        48.0f,
        48.0f,
        0.0f,
        1.0f,
        0.0f,
        0.0f,
        0.25f
    );
}

void Loner::ConfigureExplosion(
    EngineMaxing::Level& level,
    std::shared_ptr<EngineMaxing::Texture2D> explosionTexture
)
{
    m_Level = &level;

    m_ExplosionTexture = explosionTexture;
}

void Loner::Explode()
{
    if (IsDestroyed())
        return;

    if (m_Level && m_ExplosionTexture)
    {
        m_Level->AddActor(
            std::make_unique<Explosion>(
                m_ExplosionTexture,
                m_X,
                m_Y
            )
        );
    }

    Destroy();
}
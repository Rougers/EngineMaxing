#include "Loner.h"
#include "Renderer.h"
#include "Explosion.h"
#include "EnemyProjectile.h"
#include "Player.h"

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

    m_X += m_Speed * deltaTime;

    m_Body.SetPosition(m_X, m_Y);

    m_Animation.Update(deltaTime);


    if (m_X - m_Width / 2.0f > m_ScreenWidth)
    {
        Destroy();
        return;
    }


    if (m_X >= 0.0f && m_X <= m_ScreenWidth)
    {
        m_FireTimer += deltaTime;

        if (m_FireTimer >= m_FireInterval)
        {
            Shoot();

            m_FireTimer -= m_FireInterval;
        }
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

void Loner::ConfigureShooting(
    EngineMaxing::PhysicsWorld& physics,
    Player& player,
    std::shared_ptr<EngineMaxing::Texture2D> projectileTexture,
    int screenHeight
)
{
    m_Physics = &physics;

    m_Player = &player;

    m_PlayerLifetime = player.GetLifetimeToken();

    m_ProjectileTexture = projectileTexture;

    m_ScreenHeight = screenHeight;
}

void Loner::Shoot()
{
    if (!m_Level ||
        !m_Physics ||
        !m_Player ||
        !m_ProjectileTexture)
    {
        return;
    }


    if (m_PlayerLifetime.expired())
    {
        m_Player = nullptr;

        return;
    }

    if (m_Player->IsDestroyed())
        return;

    m_Level->AddActor(
        std::make_unique<EnemyProjectile>(
            m_ProjectileTexture,
            *m_Physics,
            m_X,
            m_Y,
            m_Player->GetX(),
            m_Player->GetY(),
            m_ScreenWidth,
            m_ScreenHeight
        )
    );
}
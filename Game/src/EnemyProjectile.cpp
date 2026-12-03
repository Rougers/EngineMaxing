#include "EnemyProjectile.h"
#include "Renderer.h"
#include "Player.h"

#include <iostream>
#include <cmath>
#include <vector>

EnemyProjectile::EnemyProjectile(
    std::shared_ptr<EngineMaxing::Texture2D> texture,
    EngineMaxing::PhysicsWorld& physics,
    float x,
    float y,
    float targetX,
    float targetY,
    int screenWidth,
    int screenHeight
)
    : m_Texture(texture),
    m_Body(physics, x, y),
    m_Collider(
        m_Body,
        12.0f,
        12.0f,
        true
    ),
    m_ScreenWidth(screenWidth),
    m_ScreenHeight(screenHeight)
{
    m_X = x;
    m_Y = y;

    m_Width = 16.0f;
    m_Height = 16.0f;

    m_Body.SetOwner(this);


    float directionX = targetX - x;
    float directionY = targetY - y;

    float length = std::sqrt(
        directionX * directionX +
        directionY * directionY
    );

    if (length > 0.0001f)
    {
        m_DirectionX = directionX / length;
        m_DirectionY = directionY / length;
    }


    std::vector<int> frames;

    for (int i = 0; i < 8; i++)
    {
        frames.push_back(i);
    }

    m_Animation.Play(
        frames,
        0.08f,
        true
    );
}

void EnemyProjectile::Update(float deltaTime)
{

    m_X += m_DirectionX * m_Speed * deltaTime;
    m_Y += m_DirectionY * m_Speed * deltaTime;


    m_Body.SetPosition(m_X, m_Y);


    m_Animation.Update(deltaTime);


    if (m_X < -m_Width ||
        m_X > m_ScreenWidth + m_Width ||
        m_Y < -m_Height ||
        m_Y > m_ScreenHeight + m_Height)
    {
        Destroy();
    }
}

void EnemyProjectile::Render(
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
        16,
        16
    );


    renderer.DrawRectangle(
        m_X,
        m_Y,
        12.0f,
        12.0f,
        0.0f,
        1.0f,
        1.0f,
        0.0f,
        0.25f
    );
}

void EnemyProjectile::OnCollisionEnter(
    EngineMaxing::Actor& other
)
{
    if (IsDestroyed() || other.IsDestroyed())
        return;

    Player* player = dynamic_cast<Player*>(&other);

    if (player != nullptr)
    {
        std::cout
            << "[Player] Hit by enemy projectile!"
            << std::endl;

        player->Explode();

        Destroy();
    }
}
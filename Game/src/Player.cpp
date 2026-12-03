#include "Player.h"
#include "Renderer.h"
#include "Missile.h"
#include "Explosion.h"
#include "Enemy.h"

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

    m_FireTimer = std::max(
        0.0f,
        m_FireTimer - deltaTime
    );

    if (m_Input.IsFirePressed() &&
        m_FireTimer <= 0.0f)
    {
        Shoot();

        m_FireTimer = m_FireCooldown;
    }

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

}

void Player::OnCollisionEnter(
    EngineMaxing::Actor& other
)
{
    if (IsDestroyed() || other.IsDestroyed())
        return;

    Enemy* enemy = dynamic_cast<Enemy*>(&other);

    if (enemy != nullptr)
    {
        std::cout
            << "[Player] Collision with enemy!"
            << std::endl;

        enemy->Explode();

        Explode();
    }
}

void Player::OnCollisionExit(
    EngineMaxing::Actor& other
)
{
    std::cout << "[Player] Collision ended!"
        << std::endl;
}

void Player::ConfigureShooting(
    EngineMaxing::Level& level,
    EngineMaxing::PhysicsWorld& physics,
    std::shared_ptr<EngineMaxing::Texture2D> missileTexture
)
{
    m_Level = &level;

    m_Physics = &physics;

    m_MissileTexture = missileTexture;
}

void Player::Shoot()
{
    if (!m_Level ||
        !m_Physics ||
        !m_MissileTexture)
    {
        return;
    }

    m_Level->AddActor(
        std::make_unique<Missile>(
            m_MissileTexture,
            *m_Physics,
            m_X,
            m_Y + m_Height / 2.0f + 16.0f,
            m_ScreenHeight,
            16,
            16,
            2
        )
    );
}

void Player::ConfigureExplosion(
    std::shared_ptr<EngineMaxing::Texture2D> explosionTexture
)
{
    m_ExplosionTexture = explosionTexture;
}

std::weak_ptr<bool> Player::GetLifetimeToken() const
{
    return m_LifetimeToken;
}

void Player::Explode()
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

    m_LifetimeToken.reset();

    Destroy();

    std::cout << "[Player] Destroyed!" << std::endl;
}
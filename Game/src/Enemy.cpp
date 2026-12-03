#include "Enemy.h"
#include "Explosion.h"

void Enemy::ConfigureExplosion(
    EngineMaxing::Level& level,
    std::shared_ptr<EngineMaxing::Texture2D> explosionTexture
)
{
    m_Level = &level;

    m_ExplosionTexture = explosionTexture;
}

void Enemy::Explode()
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
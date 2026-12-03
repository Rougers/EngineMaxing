#include "Explosion.h"
#include "Renderer.h"

#include <vector>

Explosion::Explosion(
    std::shared_ptr<EngineMaxing::Texture2D> texture,
    float x,
    float y
)
    : m_Texture(texture)
{
    m_X = x;
    m_Y = y;

    m_Width = 64.0f;
    m_Height = 64.0f;

    std::vector<int> frames;

    for (int i = 0; i < 10; i++)
    {
        frames.push_back(i);
    }

    m_Animation.Play(
        frames,
        0.08f,
        false
    );
}

void Explosion::Update(float deltaTime)
{
    m_Animation.Update(deltaTime);

    if (m_Animation.IsFinished())
    {
        Destroy();
    }
}

void Explosion::Render(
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
}
#include "ParallaxBackground.h"
#include "Renderer.h"

#include <cmath>

namespace EngineMaxing
{
    ParallaxBackground::ParallaxBackground(float width, float height)
        : m_Width(width), m_Height(height)
    {
    }

    void ParallaxBackground::AddLayer(
        std::shared_ptr<Texture2D> texture, float speed)
    {
        if (!texture || !texture->IsValid())
            return;

        m_Layers.push_back({ texture, speed, 0.0f });
    }

    void ParallaxBackground::Update(float deltaTime)
    {
        if (m_Height <= 0.0f)
            return;

        for (auto& layer : m_Layers)
        {
            layer.offset += layer.speed * deltaTime;
            layer.offset = std::fmod(layer.offset, m_Height);

            if (layer.offset < 0.0f)
                layer.offset += m_Height;
        }
    }

    void ParallaxBackground::Render(Renderer& renderer)
    {
        float x = m_Width / 2.0f;

        for (const auto& layer : m_Layers)
        {
            float y = m_Height / 2.0f - layer.offset;

            renderer.DrawTexture(
                *layer.texture, x, y,
                m_Width, m_Height, 0.0f
            );

            renderer.DrawTexture(
                *layer.texture, x, y + m_Height,
                m_Width, m_Height, 0.0f
            );
        }
    }
}
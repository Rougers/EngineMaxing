#pragma once

#include "Texture2D.h"

#include <memory>
#include <vector>

namespace EngineMaxing
{
    class Renderer;

    class ParallaxBackground
    {
    public:

        ParallaxBackground(float width, float height);

        void AddLayer(
            std::shared_ptr<Texture2D> texture,
            float speed
        );

        void Update(float deltaTime);

        void Render(Renderer& renderer);

    private:

        struct Layer
        {
            std::shared_ptr<Texture2D> texture;

            float speed = 0.0f;
            float offset = 0.0f;
        };

        std::vector<Layer> m_Layers;

        float m_Width;
        float m_Height;
    };
}
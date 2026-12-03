#pragma once

#include "Actor.h"
#include "Texture2D.h"
#include "Animation.h"

#include <memory>

class Explosion : public EngineMaxing::Actor
{
public:

    Explosion(
        std::shared_ptr<EngineMaxing::Texture2D> texture,
        float x,
        float y
    );

    void Update(float deltaTime) override;

    void Render(
        EngineMaxing::Renderer& renderer
    ) override;

private:

    std::shared_ptr<EngineMaxing::Texture2D> m_Texture;

    EngineMaxing::Animation m_Animation;
};
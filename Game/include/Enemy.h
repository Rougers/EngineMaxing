#pragma once

#include "Actor.h"
#include "Texture2D.h"
#include "Level.h"

#include <memory>

class Enemy : public EngineMaxing::Actor
{
public:

    void ConfigureExplosion(
        EngineMaxing::Level& level,
        std::shared_ptr<EngineMaxing::Texture2D> explosionTexture
    );

    void Explode();

protected:

    EngineMaxing::Level* m_Level = nullptr;

private:

    std::shared_ptr<EngineMaxing::Texture2D>
        m_ExplosionTexture;
};
#pragma once

#include "Application.h"
#include "Level.h"
#include "ParallaxBackground.h"
#include "PhysicsWorld.h"
#include "EnemySpawner.h"

#include <memory>

class XenonGame : public EngineMaxing::Application
{
public:

    XenonGame();

    ~XenonGame() override = default;

protected:

    bool OnCreate() override;

    void OnUpdate(float deltaTime) override;

    void OnRender(
        EngineMaxing::Renderer& renderer
    ) override;

    void OnDestroy() override;

private:

    std::unique_ptr<EngineMaxing::PhysicsWorld> m_Physics;

    std::unique_ptr<EngineMaxing::ParallaxBackground> m_Background;

    std::unique_ptr<EngineMaxing::Level> m_Level;

    std::unique_ptr<EnemySpawner> m_EnemySpawner;
};
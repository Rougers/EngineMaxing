
#pragma once

#include "Actor.h"

#include <vector>
#include <memory>

namespace EngineMaxing
{
    class Renderer;

    class Level
    {
    public:

        Level() = default;
        ~Level() = default;

        void AddActor(
            std::unique_ptr<Actor> actor
        );

        void Update(float deltaTime);

        void Render(Renderer& renderer);

        void Clear();

    private:

        std::vector<
            std::unique_ptr<Actor>
        > m_Actors;

        std::vector<
            std::unique_ptr<Actor>
        > m_PendingActors;

        bool m_Updating = false;
    };
}

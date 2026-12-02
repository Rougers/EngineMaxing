
#include "Level.h"

#include <algorithm>
#include <utility>

namespace EngineMaxing
{
    void Level::AddActor(
        std::unique_ptr<Actor> actor)
    {
        if (!actor)
            return;

        if (m_Updating)
        {
            m_PendingActors.push_back(
                std::move(actor)
            );
        }
        else
        {
            m_Actors.push_back(
                std::move(actor)
            );
        }
    }

    void Level::Update(float deltaTime)
    {
        m_Updating = true;

        // Update all actors
        for (auto& actor : m_Actors)
        {
            if (!actor->IsDestroyed())
            {
                actor->Update(deltaTime);
            }
        }

        m_Updating = false;

        // Remove destroyed actors
        m_Actors.erase(
            std::remove_if(
                m_Actors.begin(),
                m_Actors.end(),
                [](const auto& actor)
                {
                    return actor->IsDestroyed();
                }
            ),
            m_Actors.end()
        );

        // Add newly created actors
        for (auto& actor : m_PendingActors)
        {
            if (!actor->IsDestroyed())
            {
                m_Actors.push_back(
                    std::move(actor)
                );
            }
        }

        m_PendingActors.clear();
    }

    void Level::Render(Renderer& renderer)
    {
        for (auto& actor : m_Actors)
        {
            if (!actor->IsDestroyed())
            {
                actor->Render(renderer);
            }
        }
    }

    void Level::Clear()
    {
        if (m_Updating)
        {
            for (auto& actor : m_Actors)
                actor->Destroy();

            m_PendingActors.clear();
            return;
        }

        m_Actors.clear();
        m_PendingActors.clear();
    }
}

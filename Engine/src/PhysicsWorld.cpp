#include "PhysicsWorld.h"
#include "Actor.h"

#include <algorithm>
#include <iostream>

namespace EngineMaxing
{
    PhysicsWorld::PhysicsWorld()
    {
        b2WorldDef worldDef = b2DefaultWorldDef();

        worldDef.gravity = { 0.0f, 0.0f };

        m_WorldID = b2CreateWorld(&worldDef);

        if (b2World_IsValid(m_WorldID))
        {
            std::cout << "Physics World initialized"
                << std::endl;
        }
    }

    PhysicsWorld::~PhysicsWorld()
    {
        if (b2World_IsValid(m_WorldID))
        {
            b2DestroyWorld(m_WorldID);

            m_WorldID = b2_nullWorldId;
        }
    }

    void PhysicsWorld::Update(float deltaTime)
    {
        if (!b2World_IsValid(m_WorldID))
            return;

        m_Accumulator += std::clamp(
            deltaTime, 0.0f, 0.25f
        );

        while (m_Accumulator >= m_FixedTimeStep)
        {
            b2World_Step(
                m_WorldID,
                m_FixedTimeStep,
                m_SubStepCount
            );

            ProcessCollisionEvents();

            m_Accumulator -= m_FixedTimeStep;
        }
    }

    void PhysicsWorld::ProcessCollisionEvents()
    {
        b2SensorEvents events =
            b2World_GetSensorEvents(m_WorldID);

        auto getActor = [](b2ShapeId shapeID) -> Actor*
            {
                if (!b2Shape_IsValid(shapeID))
                    return nullptr;

                b2BodyId bodyID = b2Shape_GetBody(shapeID);

                if (!b2Body_IsValid(bodyID))
                    return nullptr;

                return static_cast<Actor*>(
                    b2Body_GetUserData(bodyID)
                    );
            };

        for (int i = 0; i < events.beginCount; i++)
        {
            const auto& event = events.beginEvents[i];

            Actor* actorA = getActor(event.sensorShapeId);
            Actor* actorB = getActor(event.visitorShapeId);

            if (!actorA || !actorB || actorA == actorB)
                continue;

            if (actorA->IsDestroyed() ||
                actorB->IsDestroyed())
                continue;

            actorA->OnCollisionEnter(*actorB);

            if (!actorB->IsDestroyed())
                actorB->OnCollisionEnter(*actorA);
        }

        for (int i = 0; i < events.endCount; i++)
        {
            const auto& event = events.endEvents[i];

            Actor* actorA = getActor(event.sensorShapeId);
            Actor* actorB = getActor(event.visitorShapeId);

            if (!actorA || !actorB || actorA == actorB)
                continue;

            if (actorA->IsDestroyed() ||
                actorB->IsDestroyed())
                continue;

            actorA->OnCollisionExit(*actorB);

            if (!actorB->IsDestroyed())
                actorB->OnCollisionExit(*actorA);
        }
    }

    b2WorldId PhysicsWorld::GetWorldID() const
    {
        return m_WorldID;
    }

    bool PhysicsWorld::IsValid() const
    {
        return b2World_IsValid(m_WorldID);
    }
}
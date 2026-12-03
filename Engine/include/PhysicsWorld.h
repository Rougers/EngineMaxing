#pragma once

#include <box2d/box2d.h>

namespace EngineMaxing
{
    class PhysicsWorld
    {
    public:

        PhysicsWorld();
        ~PhysicsWorld();

        PhysicsWorld(const PhysicsWorld&) = delete;
        PhysicsWorld& operator=(const PhysicsWorld&) = delete;

        void Update(float deltaTime);

        b2WorldId GetWorldID() const;

        bool IsValid() const;

    private:

        void ProcessCollisionEvents();

        b2WorldId m_WorldID = b2_nullWorldId;

        float m_Accumulator = 0.0f;

        static constexpr float m_FixedTimeStep = 1.0f / 60.0f;

        static constexpr int m_SubStepCount = 4;
    };
}

#pragma once

#include <box2d/box2d.h>

namespace EngineMaxing
{
    class PhysicsWorld;

    class Actor;

    class PhysicsBody
    {
    public:

        void SetOwner(Actor* owner);

        PhysicsBody(
            PhysicsWorld& world,
            float x,
            float y,
            b2BodyType type = b2_dynamicBody
        );

        ~PhysicsBody();

        PhysicsBody(const PhysicsBody&) = delete;

        PhysicsBody& operator=(
            const PhysicsBody&) = delete;

        void SetPosition(float x, float y);

        void SetVelocity(float x, float y);

        float GetX() const;

        float GetY() const;

        b2BodyId GetBodyID() const;

        static constexpr float PixelsPerMeter = 100.0f;

    private:

        b2BodyId m_BodyID = b2_nullBodyId;
    };
}


#include "PhysicsBody.h"
#include "PhysicsWorld.h"

namespace EngineMaxing
{
    PhysicsBody::PhysicsBody(
        PhysicsWorld& world,
        float x,
        float y,
        b2BodyType type
    )
    {
        b2BodyDef bodyDef = b2DefaultBodyDef();

        bodyDef.type = type;

        bodyDef.position = {
            x / PixelsPerMeter,
            y / PixelsPerMeter
        };

        m_BodyID = b2CreateBody(
            world.GetWorldID(),
            &bodyDef
        );
    }

    PhysicsBody::~PhysicsBody()
    {
        if (b2Body_IsValid(m_BodyID))
        {
            b2DestroyBody(m_BodyID);

            m_BodyID = b2_nullBodyId;
        }
    }

    void PhysicsBody::SetPosition(float x, float y)
    {
        if (!b2Body_IsValid(m_BodyID))
            return;

        b2Body_SetTransform(
            m_BodyID,
            {
                x / PixelsPerMeter,
                y / PixelsPerMeter
            },
            b2MakeRot(0.0f)
        );
    }

    void PhysicsBody::SetVelocity(float x, float y)
    {
        if (!b2Body_IsValid(m_BodyID))
            return;

        b2Body_SetLinearVelocity(
            m_BodyID,
            {
                x / PixelsPerMeter,
                y / PixelsPerMeter
            }
        );
    }

    float PhysicsBody::GetX() const
    {
        if (!b2Body_IsValid(m_BodyID))
            return 0.0f;

        return b2Body_GetPosition(m_BodyID).x
            * PixelsPerMeter;
    }

    float PhysicsBody::GetY() const
    {
        if (!b2Body_IsValid(m_BodyID))
            return 0.0f;

        return b2Body_GetPosition(m_BodyID).y
            * PixelsPerMeter;
    }

    void PhysicsBody::SetOwner(Actor* owner)
    {
        if (!b2Body_IsValid(m_BodyID))
            return;

        b2Body_SetUserData(m_BodyID, owner);
    }

    b2BodyId PhysicsBody::GetBodyID() const
    {
        return m_BodyID;
    }
}

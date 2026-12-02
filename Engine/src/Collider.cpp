
#include "Collider.h"
#include "PhysicsBody.h"

namespace EngineMaxing
{
    Collider::Collider(
        PhysicsBody& body,
        float width,
        float height,
        bool isSensor
    )
    {
        if (!b2Body_IsValid(body.GetBodyID()))
            return;

        if (width <= 0.0f || height <= 0.0f)
            return;

        float halfWidth =
            width / PhysicsBody::PixelsPerMeter / 2.0f;

        float halfHeight =
            height / PhysicsBody::PixelsPerMeter / 2.0f;

        b2Polygon box = b2MakeBox(
            halfWidth,
            halfHeight
        );

        b2ShapeDef shapeDef = b2DefaultShapeDef();

        shapeDef.density = 1.0f;

        shapeDef.isSensor = isSensor;

        shapeDef.enableSensorEvents = true;

        m_ShapeID = b2CreatePolygonShape(
            body.GetBodyID(),
            &shapeDef,
            &box
        );
    }

    Collider::~Collider()
    {
        if (b2Shape_IsValid(m_ShapeID))
        {
            b2DestroyShape(m_ShapeID, true);

            m_ShapeID = b2_nullShapeId;
        }
    }

    b2ShapeId Collider::GetShapeID() const
    {
        return m_ShapeID;
    }
}

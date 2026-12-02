
#pragma once

#include <box2d/box2d.h>

namespace EngineMaxing
{
    class PhysicsBody;

    class Collider
    {
    public:

        Collider(
            PhysicsBody& body,
            float width,
            float height,
            bool isSensor = true
        );

        ~Collider();

        Collider(const Collider&) = delete;

        Collider& operator=(
            const Collider&) = delete;

        b2ShapeId GetShapeID() const;

    private:

        b2ShapeId m_ShapeID = b2_nullShapeId;
    };
}

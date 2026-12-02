
#include "Actor.h"

namespace EngineMaxing
{
    void Actor::Destroy()
    {
        m_Destroyed = true;
    }

    bool Actor::IsDestroyed() const
    {
        return m_Destroyed;
    }

    void Actor::SetPosition(float x, float y)
    {
        m_X = x;
        m_Y = y;
    }

    float Actor::GetX() const
    {
        return m_X;
    }

    float Actor::GetY() const
    {
        return m_Y;
    }
}

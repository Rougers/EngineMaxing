
#include "EngineTime.h"

#include <SDL3/SDL.h>


namespace EngineMaxing
{
    Time::Time()
    {
        m_StartTime = SDL_GetTicksNS();
        m_LastTime = m_StartTime;
    }

    void Time::Update()
    {
        std::uint64_t currentTime =
            SDL_GetTicksNS();

        m_DeltaTime = static_cast<float>(
            (currentTime - m_LastTime)
            / 1000000000.0
            );

        m_ElapsedTime = static_cast<float>(
            (currentTime - m_StartTime)
            / 1000000000.0
            );

        m_LastTime = currentTime;
    }

    float Time::GetDeltaTime() const
    {
        return m_DeltaTime;
    }

    float Time::GetElapsedTime() const
    {
        return m_ElapsedTime;
    }

    float Time::GetFPS() const
    {
        if (m_DeltaTime > 0.0f)
        {
            return 1.0f / m_DeltaTime;
        }

        return 0.0f;
    }
}

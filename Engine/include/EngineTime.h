
#pragma once

#include <cstdint>

namespace EngineMaxing
{
    class Time
    {
    public:

        Time();

        void Update();

        float GetDeltaTime() const;
        float GetElapsedTime() const;
        float GetFPS() const;

    private:

        std::uint64_t m_LastTime = 0;
        std::uint64_t m_StartTime = 0;

        float m_DeltaTime = 0.0f;
        float m_ElapsedTime = 0.0f;
    };
}

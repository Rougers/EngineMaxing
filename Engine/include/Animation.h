
#pragma once

#include <vector>

namespace EngineMaxing
{
    class Animation
    {
    public:

        Animation() = default;

        void Play(
            const std::vector<int>& frames,
            float frameDuration,
            bool loop
        );

        void PlayTo(
            int targetFrame,
            float frameDuration
        );

        void Update(float deltaTime);

        void SetFrame(int frame);

        int GetCurrentFrame() const;

        bool IsFinished() const;

    private:

        std::vector<int> m_Frames;

        int m_CurrentFrame = 0;
        int m_FrameIndex = 0;

        float m_FrameDuration = 0.1f;
        float m_ElapsedTime = 0.0f;

        bool m_Loop = false;
        bool m_Finished = true;
    };
}

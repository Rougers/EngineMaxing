
#include "Animation.h"

namespace EngineMaxing
{
    void Animation::Play(
        const std::vector<int>& frames,
        float frameDuration,
        bool loop)
    {
        if (frames.empty() || frameDuration <= 0.0f)
            return;

        m_Frames = frames;

        m_FrameDuration = frameDuration;
        m_Loop = loop;

        m_FrameIndex = 0;
        m_ElapsedTime = 0.0f;

        m_CurrentFrame = m_Frames[0];

        m_Finished = false;
    }

    void Animation::PlayTo(
        int targetFrame,
        float frameDuration)
    {
        if (frameDuration <= 0.0f)
            return;

        if (m_CurrentFrame == targetFrame)
        {
            SetFrame(targetFrame);
            return;
        }

        std::vector<int> frames;

        int step =
            targetFrame > m_CurrentFrame ? 1 : -1;

        for (int frame = m_CurrentFrame;
            frame != targetFrame;
            frame += step)
        {
            frames.push_back(frame);
        }

        frames.push_back(targetFrame);

        Play(frames, frameDuration, false);
    }

    void Animation::Update(float deltaTime)
    {
        if (m_Finished || m_Frames.empty())
            return;

        m_ElapsedTime += deltaTime;

        while (m_ElapsedTime >= m_FrameDuration)
        {
            m_ElapsedTime -= m_FrameDuration;

            m_FrameIndex++;

            if (m_FrameIndex >=
                static_cast<int>(m_Frames.size()))
            {
                if (m_Loop)
                {
                    m_FrameIndex = 0;
                }
                else
                {
                    m_FrameIndex =
                        static_cast<int>(
                            m_Frames.size()
                            ) - 1;

                    m_CurrentFrame =
                        m_Frames[m_FrameIndex];

                    m_Finished = true;

                    break;
                }
            }

            m_CurrentFrame =
                m_Frames[m_FrameIndex];
        }
    }

    void Animation::SetFrame(int frame)
    {
        m_Frames.clear();

        m_CurrentFrame = frame;
        m_FrameIndex = 0;

        m_ElapsedTime = 0.0f;
        m_Finished = true;
    }

    int Animation::GetCurrentFrame() const
    {
        return m_CurrentFrame;
    }

    bool Animation::IsFinished() const
    {
        return m_Finished;
    }
}

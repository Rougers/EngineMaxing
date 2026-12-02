
#pragma once

namespace EngineMaxing
{
    class Renderer;

    class Actor
    {
    public:

        Actor() = default;
        virtual ~Actor() = default;

        virtual void Update(float deltaTime) = 0;

        virtual void Render(
            Renderer& renderer
        ) = 0;

        virtual void OnCollisionEnter(Actor& other)
        {
        }

        virtual void OnCollisionExit(Actor& other)
        {
        }

        void Destroy();

        bool IsDestroyed() const;

        void SetPosition(float x, float y);

        float GetX() const;
        float GetY() const;

    protected:

        float m_X = 0.0f;
        float m_Y = 0.0f;

        float m_Width = 64.0f;
        float m_Height = 64.0f;

        float m_Rotation = 0.0f;

    private:

        bool m_Destroyed = false;
    };
}

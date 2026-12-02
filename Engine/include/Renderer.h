#pragma once

namespace EngineMaxing
{
    class Texture2D;

    class Renderer
    {
    public:

        virtual ~Renderer() = default;

        virtual bool Initialize(
            int width,
            int height
        ) = 0;

        virtual void Clear(
            float r,
            float g,
            float b,
            float a
        ) = 0;

        virtual void DrawRectangle(
            float x,
            float y,
            float width,
            float height,
            float rotation,
            float r,
            float g,
            float b,
            float a
        ) = 0;

        virtual void DrawTexture(
            const Texture2D& texture,
            float x,
            float y,
            float width,
            float height,
            float rotation
        ) = 0;

        virtual void DrawSprite(
            const Texture2D& texture,
            float x,
            float y,
            float width,
            float height,
            float rotation,
            int frameIndex,
            int frameWidth,
            int frameHeight
        ) = 0;

        virtual void Shutdown() = 0;
    };
}
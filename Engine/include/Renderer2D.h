#pragma once

#include "Renderer.h"
#include "Shader.h"
#include "Texture2D.h"

#include <glm/glm.hpp>

namespace EngineMaxing
{
    class Renderer2D : public Renderer
    {
    public:

        Renderer2D();
        ~Renderer2D() override;

        Renderer2D(const Renderer2D&) = delete;
        Renderer2D& operator=(const Renderer2D&) = delete;

        bool Initialize(
            int width,
            int height
        ) override;

        void Clear(
            float r,
            float g,
            float b,
            float a
        ) override;

        void DrawRectangle(
            float x,
            float y,
            float width,
            float height,
            float rotation,
            float r,
            float g,
            float b,
            float a
        ) override;

        void DrawTexture(
            const Texture2D& texture,
            float x,
            float y,
            float width,
            float height,
            float rotation
        ) override;

        void DrawSprite(
            const Texture2D& texture,
            float x,
            float y,
            float width,
            float height,
            float rotation,
            int frameIndex,
            int frameWidth,
            int frameHeight
        ) override;

        void Shutdown() override;

    private:

        void DrawQuad(
            float x,
            float y,
            float width,
            float height,
            float rotation
        );

        unsigned int m_VAO;
        unsigned int m_VBO;
        unsigned int m_EBO;

        Shader m_Shader;

        glm::mat4 m_Projection{ 1.0f };
    };
}
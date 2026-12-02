
#include "Renderer2D.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>

namespace EngineMaxing
{
    // Vertex Shader
    static const char* vertexSource = R"(
#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

uniform mat4 u_Model;
uniform mat4 u_Projection;

uniform vec4 u_UVRect;

out vec2 v_TexCoord;

void main()
{
    v_TexCoord = mix(
        u_UVRect.xy,
        u_UVRect.zw,
        aTexCoord
    );

    gl_Position = u_Projection *
                  u_Model *
                  vec4(aPos, 1.0);
}
)";

    // Fragment Shader
    static const char* fragmentSource = R"(
#version 330 core

in vec2 v_TexCoord;

out vec4 FragColor;

uniform vec4 u_Color;
uniform sampler2D u_Texture;
uniform float u_UseTexture;

void main()
{
    if (u_UseTexture > 0.5)
    {
        FragColor = texture(
            u_Texture,
            v_TexCoord
        ) * u_Color;
    }
    else
    {
        FragColor = u_Color;
    }
}
)";

    Renderer2D::Renderer2D()
        : m_VAO(0),
        m_VBO(0),
        m_EBO(0)
    {
    }

    Renderer2D::~Renderer2D()
    {
        Shutdown();
    }

    bool Renderer2D::Initialize(int width, int height)
    {
        Shutdown();

        m_Projection = glm::ortho(
            0.0f,
            static_cast<float>(width),
            0.0f,
            static_cast<float>(height),
            -1.0f,
            1.0f
        );

        if (!m_Shader.Initialize(
            vertexSource, fragmentSource))
        {
            return false;
        }

        float vertices[] = {
            // Position           // UV
             0.5f,  0.5f, 0.0f,   1.0f, 1.0f,
             0.5f, -0.5f, 0.0f,   1.0f, 0.0f,
            -0.5f, -0.5f, 0.0f,   0.0f, 0.0f,
            -0.5f,  0.5f, 0.0f,   0.0f, 1.0f
        };

        unsigned int indices[] = {
            0, 3, 1,
            1, 3, 2
        };

        glGenVertexArrays(1, &m_VAO);
        glGenBuffers(1, &m_VBO);
        glGenBuffers(1, &m_EBO);

        glBindVertexArray(m_VAO);

        glBindBuffer(GL_ARRAY_BUFFER, m_VBO);

        glBufferData(
            GL_ARRAY_BUFFER,
            sizeof(vertices),
            vertices,
            GL_STATIC_DRAW
        );

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_EBO);

        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER,
            sizeof(indices),
            indices,
            GL_STATIC_DRAW
        );

        // Position Attribute
        glVertexAttribPointer(
            0,
            3,
            GL_FLOAT,
            GL_FALSE,
            5 * sizeof(float),
            nullptr
        );

        glEnableVertexAttribArray(0);

        // Texture Coordinates Attribute
        glVertexAttribPointer(
            1,
            2,
            GL_FLOAT,
            GL_FALSE,
            5 * sizeof(float),
            (void*)(3 * sizeof(float))
        );

        glEnableVertexAttribArray(1);

        glBindVertexArray(0);
        glBindBuffer(GL_ARRAY_BUFFER, 0);

        // Alpha Blending
        glEnable(GL_BLEND);

        glBlendFunc(
            GL_SRC_ALPHA,
            GL_ONE_MINUS_SRC_ALPHA
        );

        return true;
    }

    void Renderer2D::Clear(
        float r, float g, float b, float a)
    {
        glClearColor(r, g, b, a);
        glClear(GL_COLOR_BUFFER_BIT);
    }

    void Renderer2D::DrawRectangle(
        float x,
        float y,
        float width,
        float height,
        float rotation,
        float r,
        float g,
        float b,
        float a)
    {
        m_Shader.Bind();

        m_Shader.SetFloat(
            "u_UseTexture", 0.0f
        );

        m_Shader.SetVec4(
            "u_Color", r, g, b, a
        );

        m_Shader.SetVec4(
            "u_UVRect",
            0.0f, 0.0f, 1.0f, 1.0f
        );

        DrawQuad(
            x, y, width, height, rotation
        );
    }

    void Renderer2D::DrawTexture(
        const Texture2D& texture,
        float x,
        float y,
        float width,
        float height,
        float rotation)
    {
        if (!texture.IsValid())
            return;

        m_Shader.Bind();

        texture.Bind();

        m_Shader.SetFloat(
            "u_UseTexture", 1.0f
        );

        m_Shader.SetVec4(
            "u_Color",
            1.0f, 1.0f, 1.0f, 1.0f
        );

        m_Shader.SetVec4(
            "u_UVRect",
            0.0f, 0.0f, 1.0f, 1.0f
        );

        DrawQuad(
            x, y, width, height, rotation
        );

        texture.Unbind();
    }

    // Draw individual sprite
    void Renderer2D::DrawSprite(
        const Texture2D& texture,
        float x,
        float y,
        float width,
        float height,
        float rotation,
        int frameIndex,
        int frameWidth,
        int frameHeight)
    {
        if (!texture.IsValid())
            return;

        if (frameWidth <= 0 || frameHeight <= 0)
            return;

        int columns =
            texture.GetWidth() / frameWidth;

        int rows =
            texture.GetHeight() / frameHeight;

        if (columns <= 0 || rows <= 0)
            return;

        int totalFrames = columns * rows;

        if (frameIndex < 0 ||
            frameIndex >= totalFrames)
        {
            return;
        }

        int column = frameIndex % columns;
        int row = frameIndex / columns;

        float textureWidth =
            static_cast<float>(texture.GetWidth());

        float textureHeight =
            static_cast<float>(texture.GetHeight());

        // Calculate UV coordinates
        float uMin =
            (column * frameWidth) / textureWidth;

        float uMax =
            ((column + 1) * frameWidth) / textureWidth;

        float vMin = 1.0f -
            ((row + 1) * frameHeight) / textureHeight;

        float vMax = 1.0f -
            (row * frameHeight) / textureHeight;

        m_Shader.Bind();

        texture.Bind();

        m_Shader.SetFloat(
            "u_UseTexture", 1.0f
        );

        m_Shader.SetVec4(
            "u_Color",
            1.0f, 1.0f, 1.0f, 1.0f
        );

        m_Shader.SetVec4(
            "u_UVRect",
            uMin, vMin, uMax, vMax
        );

        DrawQuad(
            x, y, width, height, rotation
        );

        texture.Unbind();
    }

    void Renderer2D::DrawQuad(
        float x,
        float y,
        float width,
        float height,
        float rotation)
    {
        glm::mat4 model(1.0f);

        model = glm::translate(
            model,
            glm::vec3(x, y, 0.0f)
        );

        model = glm::rotate(
            model,
            glm::radians(rotation),
            glm::vec3(0.0f, 0.0f, 1.0f)
        );

        model = glm::scale(
            model,
            glm::vec3(width, height, 1.0f)
        );

        m_Shader.SetMat4(
            "u_Model", model
        );

        m_Shader.SetMat4(
            "u_Projection", m_Projection
        );

        glBindVertexArray(m_VAO);

        glDrawElements(
            GL_TRIANGLES,
            6,
            GL_UNSIGNED_INT,
            nullptr
        );

        glBindVertexArray(0);
    }

    void Renderer2D::Shutdown()
    {
        if (m_VAO != 0)
        {
            glDeleteVertexArrays(1, &m_VAO);
            m_VAO = 0;
        }

        if (m_VBO != 0)
        {
            glDeleteBuffers(1, &m_VBO);
            m_VBO = 0;
        }

        if (m_EBO != 0)
        {
            glDeleteBuffers(1, &m_EBO);
            m_EBO = 0;
        }

        m_Shader.Shutdown();
    }
}

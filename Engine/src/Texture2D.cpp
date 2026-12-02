
#include "Texture2D.h"

#include <glad/glad.h>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

namespace EngineMaxing
{
    Texture2D::Texture2D(const char* filepath)
    {
        int channels;

        stbi_set_flip_vertically_on_load(true);

        unsigned char* data = stbi_load(
            filepath,
            &m_Width,
            &m_Height,
            &channels,
            STBI_rgb_alpha
        );

        if (!data)
        {
            std::cerr << "Failed to load texture: "
                << filepath << std::endl;
            return;
        }

        // Magenta Color Key Transparency
        for (int i = 0; i < m_Width * m_Height * 4; i += 4)
        {
            if (data[i] == 255 &&
                data[i + 1] == 0 &&
                data[i + 2] == 255)
            {
                data[i + 3] = 0;
            }
        }

        glGenTextures(1, &m_TextureID);

        glBindTexture(GL_TEXTURE_2D, m_TextureID);

        // Texture wrapping
        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_WRAP_S,
            GL_CLAMP_TO_EDGE
        );

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_WRAP_T,
            GL_CLAMP_TO_EDGE
        );

        // Texture filtering
        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_MIN_FILTER,
            GL_NEAREST
        );

        glTexParameteri(
            GL_TEXTURE_2D,
            GL_TEXTURE_MAG_FILTER,
            GL_NEAREST
        );

        // Upload image to GPU
        glTexImage2D(
            GL_TEXTURE_2D,
            0,
            GL_RGBA8,
            m_Width,
            m_Height,
            0,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            data
        );

        stbi_image_free(data);

        glBindTexture(GL_TEXTURE_2D, 0);

        std::cout << "Texture loaded: "
            << filepath << std::endl;
    }

    Texture2D::~Texture2D()
    {
        if (m_TextureID != 0)
        {
            glDeleteTextures(1, &m_TextureID);
        }
    }

    void Texture2D::Bind() const
    {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, m_TextureID);
    }

    void Texture2D::Unbind() const
    {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, 0);
    }

    bool Texture2D::IsValid() const
    {
        return m_TextureID != 0;
    }

    int Texture2D::GetWidth() const
    {
        return m_Width;
    }

    int Texture2D::GetHeight() const
    {
        return m_Height;
    }
}

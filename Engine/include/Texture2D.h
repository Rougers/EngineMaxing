
#pragma once

namespace EngineMaxing
{
    class Texture2D
    {
    public:
        explicit Texture2D(const char* filepath);
        ~Texture2D();

        Texture2D(const Texture2D&) = delete;
        Texture2D& operator=(const Texture2D&) = delete;

        void Bind() const;
        void Unbind() const;

        bool IsValid() const;

        int GetWidth() const;
        int GetHeight() const;

    private:
        unsigned int m_TextureID = 0;

        int m_Width = 0;
        int m_Height = 0;
    };
}

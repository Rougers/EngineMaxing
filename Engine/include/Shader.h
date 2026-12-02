
#pragma once
#include <glm/glm.hpp>

namespace EngineMaxing
{
    class Shader
    {
    public:

        void SetMat4(
            const char* name,
            const glm::mat4& matrix
        ) const;

        void SetFloat(
            const char* name,
            float value
        ) const;

        Shader();
        ~Shader();

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

        bool Initialize(
            const char* vertexSource,
            const char* fragmentSource
        );

        void Bind() const;
        void Unbind() const;
        void Shutdown();

        void SetVec4(
            const char* name,
            float x,
            float y,
            float z,
            float w
        ) const;

    private:
        unsigned int m_ProgramID;

        unsigned int CompileShader(
            unsigned int type,
            const char* source
        );
    };
}

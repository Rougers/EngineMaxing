
#include "Shader.h"

#include <glad/glad.h>
#include <iostream>
#include <glm/gtc/type_ptr.hpp>

namespace EngineMaxing
{
    void Shader::SetMat4(
        const char* name,
        const glm::mat4& matrix) const
    {
        int location = glGetUniformLocation(
            m_ProgramID, name
        );

        glUniformMatrix4fv(
            location,
            1,
            GL_FALSE,
            glm::value_ptr(matrix)
        );
    }

    Shader::Shader()
        : m_ProgramID(0)
    {
    }

    Shader::~Shader()
    {
        Shutdown();
    }

    unsigned int Shader::CompileShader(
        unsigned int type,
        const char* source)
    {
        unsigned int shader = glCreateShader(type);

        glShaderSource(shader, 1, &source, nullptr);
        glCompileShader(shader);

        int success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (!success)
        {
            char infoLog[512];

            glGetShaderInfoLog(
                shader, 512, nullptr, infoLog);

            std::cerr << "Shader compilation error: "
                << infoLog << std::endl;

            glDeleteShader(shader);

            return 0;
        }

        return shader;
    }

    bool Shader::Initialize(
        const char* vertexSource,
        const char* fragmentSource)
    {
        Shutdown();

        unsigned int vertexShader = CompileShader(
            GL_VERTEX_SHADER,
            vertexSource
        );

        if (!vertexShader)
            return false;

        unsigned int fragmentShader = CompileShader(
            GL_FRAGMENT_SHADER,
            fragmentSource
        );

        if (!fragmentShader)
        {
            glDeleteShader(vertexShader);
            return false;
        }

        m_ProgramID = glCreateProgram();

        glAttachShader(m_ProgramID, vertexShader);
        glAttachShader(m_ProgramID, fragmentShader);

        glLinkProgram(m_ProgramID);

        int success;

        glGetProgramiv(
            m_ProgramID,
            GL_LINK_STATUS,
            &success
        );

        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);

        if (!success)
        {
            char infoLog[512];

            glGetProgramInfoLog(
                m_ProgramID, 512, nullptr, infoLog);

            std::cerr << "Shader linking error: "
                << infoLog << std::endl;

            Shutdown();

            return false;
        }

        return true;
    }

    void Shader::Bind() const
    {
        glUseProgram(m_ProgramID);
    }

    void Shader::Unbind() const
    {
        glUseProgram(0);
    }

    void Shader::Shutdown()
    {
        if (m_ProgramID != 0)
        {
            glDeleteProgram(m_ProgramID);
            m_ProgramID = 0;
        }
    }

    void Shader::SetVec4(
        const char* name,
        float x,
        float y,
        float z,
        float w) const
    {
        int location = glGetUniformLocation(
            m_ProgramID, name
        );

        glUniform4f(location, x, y, z, w);
    }

    void Shader::SetFloat(
        const char* name,
        float value) const
    {
        int location = glGetUniformLocation(
            m_ProgramID, name
        );

        glUniform1f(location, value);
    }

}

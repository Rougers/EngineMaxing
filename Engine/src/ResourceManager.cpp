#include "ResourceManager.h"

#include <iostream>
#include <fstream>
#include <sstream>

namespace EngineMaxing
{
    // Read file

    static bool ReadFile(
        const std::string& filepath,
        std::string& content
    )
    {
        std::ifstream file(filepath);

        if (!file.is_open())
        {
            std::cerr
                << "Failed to open file: "
                << filepath
                << std::endl;

            return false;
        }

        std::stringstream buffer;

        buffer << file.rdbuf();

        content = buffer.str();

        return !file.bad();
    }

    // Load texture

    std::shared_ptr<Texture2D>
        ResourceManager::LoadTexture(
            const std::string& filepath
        )
    {
        auto it = m_Textures.find(filepath);

        if (it != m_Textures.end())
        {
            std::cout
                << "Reusing texture: "
                << filepath
                << std::endl;

            return it->second;
        }

        auto texture =
            std::make_shared<Texture2D>(
                filepath.c_str()
            );

        if (!texture->IsValid())
            return nullptr;

        m_Textures[filepath] = texture;

        std::cout
            << "Texture loaded: "
            << filepath
            << std::endl;

        return texture;
    }

    // Get texture

    std::shared_ptr<Texture2D>
        ResourceManager::GetTexture(
            const std::string& filepath
        ) const
    {
        auto it = m_Textures.find(filepath);

        if (it != m_Textures.end())
            return it->second;

        return nullptr;
    }

    // Unload texture

    void ResourceManager::UnloadTexture(
        const std::string& filepath
    )
    {
        m_Textures.erase(filepath);
    }

    // Load shader

    std::shared_ptr<Shader>
        ResourceManager::LoadShader(
            const std::string& name,
            const std::string& vertexPath,
            const std::string& fragmentPath
        )
    {
        auto it = m_Shaders.find(name);

        if (it != m_Shaders.end())
        {
            std::cout
                << "Reusing shader: "
                << name
                << std::endl;

            return it->second;
        }

        std::string vertexSource;
        std::string fragmentSource;

        if (!ReadFile(vertexPath, vertexSource))
            return nullptr;

        if (!ReadFile(fragmentPath, fragmentSource))
            return nullptr;

        auto shader = std::make_shared<Shader>();

        if (!shader->Initialize(
            vertexSource.c_str(),
            fragmentSource.c_str()
        ))
        {
            std::cerr
                << "Failed to load shader: "
                << name
                << std::endl;

            return nullptr;
        }

        m_Shaders[name] = shader;

        std::cout
            << "Shader loaded: "
            << name
            << std::endl;

        return shader;
    }

    // Get shader

    std::shared_ptr<Shader>
        ResourceManager::GetShader(
            const std::string& name
        ) const
    {
        auto it = m_Shaders.find(name);

        if (it != m_Shaders.end())
            return it->second;

        return nullptr;
    }

    // Unload shader

    void ResourceManager::UnloadShader(
        const std::string& name
    )
    {
        m_Shaders.erase(name);
    }

    // Clear resources

    void ResourceManager::Clear()
    {
        m_Textures.clear();
        m_Shaders.clear();
    }
}
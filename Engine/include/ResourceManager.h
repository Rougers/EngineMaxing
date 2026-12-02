#pragma once

#include "Texture2D.h"
#include "Shader.h"

#include <string>
#include <memory>
#include <unordered_map>

namespace EngineMaxing
{
    class ResourceManager
    {
    public:

        ResourceManager() = default;
        ~ResourceManager() = default;

        ResourceManager(const ResourceManager&) = delete;

        ResourceManager& operator=(
            const ResourceManager&
            ) = delete;

        // Textures

        std::shared_ptr<Texture2D> LoadTexture(
            const std::string& filepath
        );

        std::shared_ptr<Texture2D> GetTexture(
            const std::string& filepath
        ) const;

        void UnloadTexture(
            const std::string& filepath
        );

        // Shaders

        std::shared_ptr<Shader> LoadShader(
            const std::string& name,
            const std::string& vertexPath,
            const std::string& fragmentPath
        );

        std::shared_ptr<Shader> GetShader(
            const std::string& name
        ) const;

        void UnloadShader(
            const std::string& name
        );

        // Resources

        void Clear();

    private:

        std::unordered_map<
            std::string,
            std::shared_ptr<Texture2D>
        > m_Textures;

        std::unordered_map<
            std::string,
            std::shared_ptr<Shader>
        > m_Shaders;
    };
}
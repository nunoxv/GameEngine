#pragma once

#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
#include <xe/Renderer.h>
#include <xe/Texture.h>

namespace xe {

    class ResourceManager {
    public:
        ResourceManager(Renderer& renderer, std::string assetsRoot, std::string shaderRoot);

        ResourceManager(const ResourceManager&) = delete;
        ResourceManager& operator=(const ResourceManager&) = delete;

        // Loads and caches a texture 
        std::shared_ptr<Texture> texture(const std::string& relativePath,
            const TextureOptions& options = {});

        // Builds and caches a procedural RGBA texture 
        std::shared_ptr<Texture> generatedTexture(
            const std::string& key, int width, int height,
            const std::function<void(std::vector<unsigned char>& rgba)>& fill,
            const TextureOptions& options = {});

        // Loads and caches
        std::shared_ptr<Shader> shader(const std::string& name);

        bool assetExists(const std::string& relativePath) const;

    private:
        std::string fullPath(const std::string& relativePath) const;

        Renderer& renderer;
        std::string assetsRoot;
        std::string shaderRoot;
        std::unordered_map<std::string, std::shared_ptr<Texture>> textures;
        std::unordered_map<std::string, std::shared_ptr<Shader>> shaders;
    };

} 
#include <xe/ResourceManager.h>

#include <filesystem>
#include <utility>

namespace xe {

    ResourceManager::ResourceManager(Renderer& renderer, std::string assetsRoot, std::string shaderRoot) : renderer(renderer),
	assetsRoot(std::move(assetsRoot)),
	shaderRoot(std::move(shaderRoot)) {
    }

    std::string ResourceManager::fullPath(const std::string& relativePath) const {
        return (std::filesystem::path(assetsRoot) / relativePath).string();
    }

    bool ResourceManager::assetExists(const std::string& relativePath) const {
        return std::filesystem::exists(fullPath(relativePath));
    }

    std::shared_ptr<Texture> ResourceManager::texture(const std::string& relativePath, const TextureOptions& options) {
        // Cache hit: return existing GPU texture immediately without disk I/O
        if (auto it = textures.find(relativePath); it != textures.end()) {
            return it->second;
        }

        // Cache miss: load via the abstract Renderer backend, store, and return
        auto tex = renderer.createTextureFromFile(fullPath(relativePath), options);
        textures.emplace(relativePath, tex);
        return tex;
    }

    std::shared_ptr<Texture> ResourceManager::generatedTexture(
        const std::string& key, int width, int height,
        const std::function<void(std::vector<unsigned char>&)>& fill,
        const TextureOptions& options) {
        // Prefix key so procedural textures never collide with file paths
        const std::string cacheKey = "generated:" + key;
        if (auto it = textures.find(cacheKey); it != textures.end()) {
            return it->second;
        }

        // Allocate zero-initialized RGBA buffer, let caller populate pixels, and upload to GPU
        std::vector<unsigned char> rgba(static_cast<size_t>(width) * height * 4, 0);
        fill(rgba);

        auto tex = renderer.createTextureFromPixels(width, height, rgba.data(), options);
        textures.emplace(cacheKey, tex);
        return tex;
    }

    std::shared_ptr<Shader> ResourceManager::shader(const std::string& name) {
        if (auto it = shaders.find(name); it != shaders.end()) {
            return it->second;
        }

        const auto base = std::filesystem::path(shaderRoot) / name;
        auto compiled = renderer.createShader(base.string() + ".vert", base.string() + ".frag");
        shaders.emplace(name, compiled);
        return compiled;
    }

} 
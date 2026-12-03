#pragma once

#include <memory>
#include <string>
#include <xe/Renderer.h>
#include "GLObjects.h"

struct SDL_Window;

namespace xe {
    class ResourceManager;
}

namespace xe::detail {

    class OpenGLRenderer final : public Renderer {
    public:
        OpenGLRenderer(SDL_Window* window, int logicalWidth, int logicalHeight);

        // Loads the sprite shader and creates the unit quad VAO/VBO (requires active GL context)
        void initialize(ResourceManager& resources);

        std::shared_ptr<Shader> createShader(const std::string& vertexPath,
            const std::string& fragmentPath) override;
        std::shared_ptr<Texture> createTextureFromFile(const std::string& path,
            const TextureOptions& options) override;
        std::shared_ptr<Texture> createTextureFromPixels(int width, int height,
            const unsigned char* rgba,
            const TextureOptions& options) override;

        void beginFrame(const glm::vec4& clearColor) override;
        void drawSprite(const SpriteDraw& sprite) override;
        void endFrame() override;

        glm::vec2 viewportSize() const override {
            return { static_cast<float>(width), static_cast<float>(height) };
        }

    private:
        SDL_Window* window = nullptr;     // Non-owning handle (owned by xe::Window)
        int width = 0;
        int height = 0;
        std::shared_ptr<GLShader> shader;
        std::unique_ptr<QuadMesh> quad;   // Shared 1x1 unit quad reused for every sprite
        glm::mat4 projection{ 1.f };
    };

}  
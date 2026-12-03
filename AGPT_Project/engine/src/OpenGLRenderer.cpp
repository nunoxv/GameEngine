#include "OpenGLRenderer.h"

#include <cstring>
#include <stdexcept>
#include <vector>
#include <SDL3/SDL.h>
#include <glm/gtc/matrix_transform.hpp>
#include <xe/ResourceManager.h>

namespace xe::detail {
    namespace {

        struct SurfaceDeleter {
            void operator()(SDL_Surface* s) const { SDL_DestroySurface(s); }
        };
        using SurfacePtr = std::unique_ptr<SDL_Surface, SurfaceDeleter>;

    } 

    OpenGLRenderer::OpenGLRenderer(SDL_Window* window, int logicalWidth, int logicalHeight)
        : window(window),
        width(logicalWidth),
        height(logicalHeight),
        projection(glm::ortho(0.f, static_cast<float>(logicalWidth),
            static_cast<float>(logicalHeight), 0.f, -1.f, 1.f)) {
    }

    void OpenGLRenderer::initialize(ResourceManager& resources) {
        shader = std::static_pointer_cast<GLShader>(resources.shader("sprite"));
        quad = std::make_unique<QuadMesh>();

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }

    std::shared_ptr<Shader> OpenGLRenderer::createShader(const std::string& vertexPath,
        const std::string& fragmentPath) {
        return std::make_shared<GLShader>(vertexPath, fragmentPath);
    }

    std::shared_ptr<Texture> OpenGLRenderer::createTextureFromPixels(int texWidth, int texHeight,
        const unsigned char* rgba,
        const TextureOptions& options) {
        return std::make_shared<GLTexture>(texWidth, texHeight, rgba, options.repeat);
    }

    std::shared_ptr<Texture> OpenGLRenderer::createTextureFromFile(const std::string& path,
        const TextureOptions& options) {
        SurfacePtr loaded(SDL_LoadBMP(path.c_str()));
        if (!loaded) {
            throw std::runtime_error("Cannot load BMP '" + path + "': " + SDL_GetError());
        }

        SurfacePtr rgba(SDL_ConvertSurface(loaded.get(), SDL_PIXELFORMAT_RGBA32));
        if (!rgba) {
            throw std::runtime_error("Cannot convert BMP '" + path + "': " + SDL_GetError());
        }

        const int texWidth = rgba->w;
        const int texHeight = rgba->h;
        const std::size_t rowBytes = static_cast<std::size_t>(texWidth) * 4;
        std::vector<unsigned char> pixels(rowBytes * texHeight);

        // Strip any SDL row-pitch padding into a tightly packed RGBA buffer
        for (int y = 0; y < texHeight; ++y) {
            const auto* srcRow = static_cast<const unsigned char*>(rgba->pixels) +
                static_cast<std::size_t>(y) * rgba->pitch;
            std::memcpy(&pixels[static_cast<std::size_t>(y) * rowBytes], srcRow, rowBytes);
        }

        if (options.magentaColorKey) {
            for (std::size_t i = 0; i < pixels.size(); i += 4) {
                if (pixels[i] >= 170 && pixels[i + 1] <= 20 && pixels[i + 2] >= 170) {
                    pixels[i] = pixels[i + 1] = pixels[i + 2] = pixels[i + 3] = 0;
                }
            }
        }

        return std::make_shared<GLTexture>(texWidth, texHeight, pixels.data(), options.repeat);
    }

    void OpenGLRenderer::beginFrame(const glm::vec4& clearColor) {
        int pixelWidth = width;
        int pixelHeight = height;
        SDL_GetWindowSizeInPixels(window, &pixelWidth, &pixelHeight);
        glViewport(0, 0, pixelWidth, pixelHeight);

        glClearColor(clearColor.r, clearColor.g, clearColor.b, clearColor.a);
        glClear(GL_COLOR_BUFFER_BIT);

        // Bind shared shader state and unit quad once per frame
        shader->use();
        shader->setMat4("uProjection", projection);
        shader->setInt("uTexture", 0);
        quad->bind();
    }

    void OpenGLRenderer::drawSprite(const SpriteDraw& sprite) {
        if (!sprite.texture) return;

        glm::mat4 model(1.f);
        model = glm::translate(model, glm::vec3(sprite.position, 0.f));
        model = glm::rotate(model, sprite.rotation, glm::vec3(0.f, 0.f, 1.f));
        model = glm::scale(model, glm::vec3(sprite.size * sprite.scale, 1.f));

        shader->setMat4("uModel", model);
        shader->setVec4("uUvRect", sprite.uv);
        shader->setVec4("uTint", sprite.tint);

        static_cast<const GLTexture*>(sprite.texture)->bind(0);
        quad->draw();
    }

    void OpenGLRenderer::endFrame() {
        SDL_GL_SwapWindow(window);
    }

}  
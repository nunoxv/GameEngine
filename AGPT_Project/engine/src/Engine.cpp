#include <xe/Engine.h>

#include <algorithm>
#include <filesystem>
#include <utility>
#include <SDL3/SDL.h>
#include <xe/InputManager.h>
#include <xe/Level.h>
#include <xe/ResourceManager.h>
#include <xe/Window.h>
#include "OpenGLRenderer.h"
#include "SdlWrappers.h"

    std::string defaultShaderDir() {
        const char* base = SDL_GetBasePath();  
        return (std::filesystem::path(base ? base : "./") / "shaders").string();
    }

namespace xe {

    // Members are constructed top-to-bottom and destroyed bottom-to-top automatically:
    struct Engine::Impl {
        explicit Impl(const EngineConfig& c)
            : config(c),
            window(c.title, c.width, c.height),
            context(static_cast<SDL_Window*>(window.nativeHandle())),
            renderer(static_cast<SDL_Window*>(window.nativeHandle()), c.width, c.height),
            resources(renderer, c.assetsDir,
                c.shadersDir.empty() ? defaultShaderDir() : c.shadersDir) {
            renderer.initialize(resources);
        }

        EngineConfig config;
        detail::SdlSystem sdl;
        Window window;
        detail::GlContext context;
        detail::OpenGLRenderer renderer;
        ResourceManager resources;
        InputManager input;
        std::unique_ptr<Level> level;
        std::unique_ptr<Level> pending;
        bool running = true;
    };

    Engine::Engine(const EngineConfig& config) : impl(std::make_unique<Impl>(config)) {}
    Engine::~Engine() = default;

    void Engine::setLevel(std::unique_ptr<Level> level) { impl->pending = std::move(level); }
    void Engine::quit() { impl->running = false; }
    InputManager& Engine::input() { return impl->input; }
    ResourceManager& Engine::resources() { return impl->resources; }
    Renderer& Engine::renderer() { return impl->renderer; }
    Window& Engine::window() { return impl->window; }
    void Engine::setWindowTitle(const std::string& title) { impl->window.setTitle(title); }

    int Engine::run() {
        Impl& engine = *impl;
        const double freq = static_cast<double>(SDL_GetPerformanceFrequency());
        const double fixedStep = std::max(1e-4, static_cast<double>(engine.config.fixedTimeStep));
        Uint64 prevTicks = SDL_GetPerformanceCounter();
        double accumulator = 0.0;

        while (engine.running) {
            // Safe level swap
            if (engine.pending) {
                engine.level.reset();
                engine.level = std::move(engine.pending);
                engine.level->onLoad();
                prevTicks = SDL_GetPerformanceCounter();  // Exclude asset loading time from frame 1 dt
            }

            // Input events
            SDL_Event e;
            while (SDL_PollEvent(&e)) {
                if (e.type == SDL_EVENT_QUIT) engine.running = false;
                engine.input.handleNativeEvent(&e);
            }
            engine.input.update();

            // Measure elapsed frame time (clamped to 0.25s to prevent physics spiral-of-death)
            const Uint64 now = SDL_GetPerformanceCounter();
            const double dt = std::min(0.25, static_cast<double>(now - prevTicks) / freq);
            prevTicks = now;

            if (!engine.level) continue;

            // Update game logic & step Box2D at a fixed rate
            engine.level->update(static_cast<float>(dt));
            accumulator += dt;
            while (accumulator >= fixedStep) {
                engine.level->fixedUpdate(static_cast<float>(fixedStep));
                accumulator -= fixedStep;
            }
            engine.level->cleanup();

            engine.renderer.beginFrame(engine.config.clearColor);
            engine.level->render(engine.renderer);
            engine.renderer.endFrame();
        }

        return 0;
    }

}  
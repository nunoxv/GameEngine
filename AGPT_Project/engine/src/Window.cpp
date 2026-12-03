#include <xe/Window.h>
#include <stdexcept>
#include <SDL3/SDL.h>

namespace xe {

    Window::Window(const std::string& title, int w, int h) : width(w), height(h) {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
        SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

        // Create the window
        window = SDL_CreateWindow(title.c_str(), w, h, SDL_WINDOW_OPENGL);
        if (!window) {
            throw std::runtime_error(std::string("SDL_CreateWindow failed: ") + SDL_GetError());
        }
    }

    Window::~Window() {
        if (window) {
            SDL_DestroyWindow(window);
        }
    }

    void Window::setTitle(const std::string& title) {
        SDL_SetWindowTitle(window, title.c_str());
    }

}  
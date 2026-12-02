#pragma once

namespace xe {

    struct TextureOptions {
        bool repeat = false;          // Wrap texture coordinates (GL_REPEAT) vs. clamp to edge
        bool magentaColorKey = true;  // Treat bright magenta pixels as transparent on load
    };

    class Texture {
    public:
        virtual ~Texture() = default;

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        int width() const { return w_; }
        int height() const { return h_; }

    protected:
        Texture(int w, int h) : w_(w), h_(h) {}

    private:
        int w_ = 0;
        int h_ = 0;
    };

    class Shader {
    public:
        virtual ~Shader() = default;

        Shader(const Shader&) = delete;
        Shader& operator=(const Shader&) = delete;

    protected:
        Shader() = default;
    };

}  // namespace xe
#pragma once

#include <memory>
#include <glm/glm.hpp>
#include <xe/Texture.h>

namespace xe {

    class SpriteSheet {
    public:
        SpriteSheet(std::shared_ptr<Texture> texture, int columns, int rows);

        // Helper factory when tile pixel dimensions are known (e.g., 64x64) instead of grid counts
        static std::shared_ptr<SpriteSheet> frameSize(std::shared_ptr<Texture> texture,
            int frameWidth, int frameHeight);

        glm::vec4 frameUV(int frame) const;   
        glm::vec2 frameSize() const;         

        int frameCount() const { return columns * rows; }
        const Texture& texture() const { return *textureSprite; }

    private:
        std::shared_ptr<Texture> textureSprite;
        int columns;
        int rows;
    };

}  
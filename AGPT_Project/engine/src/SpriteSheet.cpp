#include <xe/SpriteSheet.h>
#include <algorithm>
#include <iostream>
#include <utility>

namespace xe {

    SpriteSheet::SpriteSheet(std::shared_ptr<Texture> texture, int columns, int rows)
        : textureSprite(std::move(texture)),
        columns(std::max(1, columns)),
        rows(std::max(1, rows)) {
    }

    std::shared_ptr<SpriteSheet> SpriteSheet::frameSize(std::shared_ptr<Texture> texture,
        int frameWidth, int frameHeight) {
        const int cols = texture ? texture->width() / std::max(1, frameWidth) : 1;
        const int rows = texture ? texture->height() / std::max(1, frameHeight) : 1;
        return std::make_shared<SpriteSheet>(std::move(texture), cols, rows);
    }

    glm::vec4 SpriteSheet::frameUV(int frame) const {
        // Clamp frame index to valid grid bounds [0, columns * rows - 1]
        frame = std::clamp(frame, 0, frameCount() - 1);

        // Convert 1D frame index into 2D grid coordinates (row-major, left-to-right, top-to-bottom)
        const int col = frame % columns;
        const int row = frame / columns;

        // Return normalized [0, 1] UV bounds: (u0, v0) = top-left, (u1, v1) = bottom-right
        return {
            float(col) / columns,
            float(row) / rows,
            float(col + 1) / columns,
            float(row + 1) / rows
        };
    }

    glm::vec2 SpriteSheet::frameSize() const {
        if (!textureSprite) return { 0.f, 0.f };
        return { float(textureSprite->width()) / columns, float(textureSprite->height()) / rows };
    }

}  
#pragma once

#include <memory>
#include <xe/Actor.h>
#include <xe/Texture.h>

namespace xe {

    class ParallaxLayer : public Actor {
    public:
        ParallaxLayer(Level& level, std::shared_ptr<Texture> texture, float speedPixelsPerSecond,
            int drawLayer, float tileScale = 1.f);

        void update(float dt) override;
        void render(Renderer& renderer) override;

    private:
        std::shared_ptr<Texture> texture;
        float speed;
        float tileScale;
        float offset = 0.f; 
    };
}  
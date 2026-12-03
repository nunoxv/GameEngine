#include <xe/Actor.h>

#include <xe/Level.h>
#include <xe/Renderer.h>

namespace xe {

    Actor::Actor(Level& level) : ownerLevel(level) {}
    Actor::~Actor() = default;

    void Actor::createBody(BodyType type) {
        const BodyDesc desc{ type, position };
        physicsBody = ownerLevel.physics().createBody(desc, this);
    }

    void Actor::render(Renderer& renderer) {
        if (!sheet) return;

        const int activeFrame = animator.hasClip() ? animator.frame() : frame;

        SpriteDraw draw;
        draw.texture = &sheet->texture();
        draw.uv = sheet->frameUV(activeFrame);
        draw.position = position;
        draw.size = (spriteSize.x > 0.f && spriteSize.y > 0.f) ? spriteSize : sheet->frameSize();
        draw.rotation = rotation;
        draw.scale = scale;
        draw.tint = tint;

        renderer.drawSprite(draw);
    }

} 
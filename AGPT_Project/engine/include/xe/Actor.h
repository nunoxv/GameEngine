#pragma once

#include <cstdint>
#include <memory>
#include <glm/glm.hpp>
#include <xe/Animation.h>
#include <xe/Physics.h>
#include <xe/SpriteSheet.h>

namespace xe {

    class Level;
    class Renderer;

    class Actor {
    public:
        explicit Actor(Level& level);
        virtual ~Actor();

        Actor(const Actor&) = delete;
        Actor& operator=(const Actor&) = delete;

        virtual void update(float) {}
        virtual void afterPhysics() {}
        virtual void onOverlap(Actor&) {}
        virtual void render(Renderer& renderer);

        void destroy() { isAlive = false; }
        bool alive() const { return isAlive; }
        std::uint64_t id() const { return actorId; }

        Level& level() { return ownerLevel; }
        const Level& level() const { return ownerLevel; }

        bool hasBody() const { return physicsBody != nullptr; }
        PhysicsBody& body() { return *physicsBody; }
        const PhysicsBody& body() const { return *physicsBody; }

        // Visual transform & appearance (pixel space and radians)
        glm::vec2 position{ 0.f };
        float rotation = 0.f;
        glm::vec2 scale{ 1.f };
        glm::vec2 spriteSize{ 0.f };  // (0, 0) defaults to the SpriteSheet's frame size
        glm::vec4 tint{ 1.f };
        int layer = 0;                // Lower values draw further back
        int frame = 0;                // Used when no animation clip is active

        std::shared_ptr<SpriteSheet> sheet;
        Animator animator;

    protected:
        void createBody(BodyType type);

    private:
        friend class Level;

        Level& ownerLevel;
        std::unique_ptr<PhysicsBody> physicsBody;
        bool isAlive = true;
        std::uint64_t actorId = 0;
    };

} 
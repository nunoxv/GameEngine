#pragma once

#include <cstdint>
#include <memory>
#include <vector>
#include <glm/glm.hpp>

// RAII facade over Box2D v3 using pixel coordinates internally converted to meters.
namespace xe {

    enum class BodyType { Static, Kinematic, Dynamic };

    struct ShapeDesc {
        enum class Kind { Box, Circle };
        Kind kind = Kind::Box;
        glm::vec2 halfExtents{ 8.f, 8.f };  // Pixels (for Box)
        float radius = 8.f;               // Pixels (for Circle)
        bool sensor = false;
        std::uint16_t category = 0x0001;
        std::uint16_t mask = 0xFFFF;
    };

    struct BodyDesc {
        BodyType type = BodyType::Kinematic;
        glm::vec2 position{ 0.f };          // Pixels
    };

    class PhysicsBody {
    public:
        struct Impl;
        explicit PhysicsBody(std::unique_ptr<Impl> impl);
        ~PhysicsBody();

        PhysicsBody(const PhysicsBody&) = delete;
        PhysicsBody& operator=(const PhysicsBody&) = delete;

        void addShape(const ShapeDesc& shape);
        glm::vec2 position() const;
        void setPosition(glm::vec2 p);
        void setVelocity(glm::vec2 v);

    private:
        std::unique_ptr<Impl> impl_;
    };

    class PhysicsWorld {
    public:
        struct Overlap {
            void* sensor;
            void* visitor;
        };

        PhysicsWorld();
        ~PhysicsWorld();

        PhysicsWorld(const PhysicsWorld&) = delete;
        PhysicsWorld& operator=(const PhysicsWorld&) = delete;

        std::unique_ptr<PhysicsBody> createBody(const BodyDesc& desc, void* userData);
        void step(float dt);
        const std::vector<Overlap>& overlaps() const;

    private:
        struct Impl;
        std::unique_ptr<Impl> impl_;
    };

}  // namespace xe
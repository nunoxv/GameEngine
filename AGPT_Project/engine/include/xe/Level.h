#pragma once

#include <cstdint>
#include <memory>
#include <vector>
#include <xe/Actor.h>
#include <xe/Physics.h>

namespace xe {

    class Engine;
    class Renderer;

    // Owns all scene Actors and the Box2D PhysicsWorld.
    class Level {
    public:
        explicit Level(Engine& engine);
        virtual ~Level();

        Level(const Level&) = delete;
        Level& operator=(const Level&) = delete;

        Actor* addActor(std::unique_ptr<Actor> actor);
        Actor* find(std::uint64_t id);

        virtual void onLoad() {}
        virtual void onUpdate(float) {}

        void update(float dt);
        void fixedUpdate(float dt);
        void cleanup();
        void render(Renderer& renderer);

        Engine& engine() { return ownerEngine; }
        PhysicsWorld& physics() { return physicsWorld; }

    private:
        void flushPending();

        Engine& ownerEngine;
        PhysicsWorld physicsWorld;
        std::vector<std::unique_ptr<Actor>> activeActors;
        std::vector<std::unique_ptr<Actor>> pendingActors;
        std::vector<Actor*> drawList;
        std::uint64_t nextActorId = 1;
    };

}  
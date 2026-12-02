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
    // `physics_` is declared before `actors_` and `pending_` so Box2D bodies are
    // destroyed before the physics world is torn down.
    class Level {
    public:
        explicit Level(Engine& engine);
        virtual ~Level();

        Level(const Level&) = delete;
        Level& operator=(const Level&) = delete;

        // Queues an Actor in `pending_` so `actors_` is not mutated mid-iteration.
        Actor* addActor(std::unique_ptr<Actor> actor);

        // Returns nullptr if the actor does not exist or has been marked destroyed.
        Actor* find(std::uint64_t id);

        virtual void onLoad() {}
        virtual void onUpdate(float dt) { (void)dt; }

        void update(float dt);
        void fixedUpdate(float dt);
        void cleanup();
        void render(Renderer& renderer);

        Engine& engine() { return engine_; }
        PhysicsWorld& physics() { return physics_; }

    private:
        void flushPending();

        Engine& engine_;
        PhysicsWorld physics_;
        std::vector<std::unique_ptr<Actor>> actors_;
        std::vector<std::unique_ptr<Actor>> pending_;
        std::vector<Actor*> drawList_;
        std::uint64_t nextId_ = 1;
    };

}  // namespace xe
#include <xe/Level.h>

#include <algorithm>
#include <utility>
#include <xe/Renderer.h>

namespace xe {

    Level::Level(Engine& engine) : ownerEngine(engine) {}
    Level::~Level() = default;

    Actor* Level::addActor(std::unique_ptr<Actor> actor) {
        if (!actor) return nullptr;
        Actor* raw = actor.get();
        raw->actorId = nextActorId++;
        pendingActors.push_back(std::move(actor));
        return raw;
    }

    void Level::flushPending() {
        for (auto& actor : pendingActors) {
            activeActors.push_back(std::move(actor));
        }
        pendingActors.clear();
    }

    Actor* Level::find(std::uint64_t id) {
        auto findIn = [id](const std::vector<std::unique_ptr<Actor>>& list) -> Actor* {
            for (const auto& actor : list) {
                if (actor->id() == id) return actor->alive() ? actor.get() : nullptr;
            }
            return nullptr;
            };

        if (Actor* found = findIn(activeActors)) return found;
        return findIn(pendingActors);
    }

    void Level::update(float dt) {
        flushPending();
        onUpdate(dt);

        // Index-based loop stays valid if update() spawns new actors into `pendingActors`
        for (std::size_t i = 0; i < activeActors.size(); ++i) {
            Actor& actor = *activeActors[i];
            if (!actor.alive()) continue;
            actor.animator.update(dt);
            actor.update(dt);
        }
    }

    void Level::fixedUpdate(float dt) {
        physicsWorld.step(dt);

        for (auto& actor : activeActors) {
            if (actor->alive() && actor->hasBody()) {
                actor->position = actor->body().position();
            }
        }

        for (const auto& overlap : physicsWorld.overlaps()) {
            Actor* sensor = static_cast<Actor*>(overlap.sensor);
            Actor* visitor = static_cast<Actor*>(overlap.visitor);
            if (!sensor || !visitor || !sensor->alive() || !visitor->alive()) continue;

            sensor->onOverlap(*visitor);
            if (visitor->alive()) {
                visitor->onOverlap(*sensor);
            }
        }

        for (auto& actor : activeActors) {
            if (actor->alive() && actor->hasBody()) {
                actor->afterPhysics();
            }
        }
    }

    void Level::cleanup() {
        activeActors.erase( std::remove_if(activeActors.begin(), activeActors.end(),
        [](const std::unique_ptr<Actor>& actor) { return !actor->alive(); }),
        activeActors.end());
    }

    void Level::render(Renderer& renderer) {
        drawList.clear();
        for (auto& actor : activeActors) {
            if (actor->alive()) {
                drawList.push_back(actor.get());
            }
        }

        std::stable_sort(drawList.begin(), drawList.end(),
            [](const Actor* a, const Actor* b) { return a->layer < b->layer; });

        for (Actor* actor : drawList) {
            actor->render(renderer);
        }
    }

} 
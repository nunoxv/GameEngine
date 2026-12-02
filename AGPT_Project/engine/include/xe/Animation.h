#pragma once

#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

namespace xe {

    struct Animation {
        std::vector<int> frames;   // Ordered list of tile indices inside a SpriteSheet
        float frameTime = 0.1f;    // Duration (in seconds) each frame stays on screen
        bool loop = true;          // true = repeat continuously; false = one-shot (stops on last frame)
    };

    class Animator {
    public:
        // Registers or replaces a named animation clip.
        void add(const std::string& name, Animation animation);

        void play(const std::string& name, bool restart = false);

        // Advances the animation timer by `dt` seconds and steps frame indices when needed.
        void update(float dt);

        bool hasClip() const { return currentClip() != nullptr; }
        int frame() const;
        bool hasFinished() const { return isFinished; }
        const std::string& currentName() const { return name_; }

    private:
        const Animation* currentClip() const;

        std::unordered_map<std::string, Animation> clips;
        std::string name_;                   // Name of the active clip
        float time = 0.f;                   // Accumulated time within the current frame
        std::size_t index = 0;              // Current index into the active clip's frames
        bool isFinished = false;              // True when a one-shot clip reaches its final frame
    };

}  
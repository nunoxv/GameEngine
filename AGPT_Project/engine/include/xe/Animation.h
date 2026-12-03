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
        void add(const std::string& clipName, Animation animation);

        // Switches to `clipName` (ignored if already playing unless `restart` is true).
        void play(const std::string& clipName, bool restart = false);

        // Advances the animation timer by `dt` seconds and steps frame indices when needed.
        void update(float dt);

        bool hasClip() const { return currentClip() != nullptr; }
        int frame() const;
        bool hasFinished() const { return finished; }
        const std::string& currentName() const { return activeClipName; }

    private:
        const Animation* currentClip() const;

        std::unordered_map<std::string, Animation> clips;
        std::string activeClipName;   // Name of the currently playing clip
        float elapsedTime = 0.f;      // Time accumulated on the current frame
        std::size_t frameIndex = 0;   // Position inside the active clip's `frames` vector
        bool finished = false;        // True once a non-looping clip reaches its last frame
    };

} 
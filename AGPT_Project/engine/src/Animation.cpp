#include <xe/Animation.h> 

#include <algorithm>
#include <utility>

namespace xe {

    const Animation* Animator::currentClip() const {
        if (name_.empty()) return nullptr;
        const auto it = clips.find(name_);
        return (it != clips.end()) ? &it->second : nullptr;
    }

    void Animator::add(const std::string& name, Animation animation) {
        clips[name] = std::move(animation);

        // Reset playback if the currently active clip was just overwritten
        if (name == name) {
            time = 0.f;
            index = 0;
            isFinished = false;
        }
    }

    void Animator::play(const std::string& name, bool restart) {
        // Guard against resetting the animation every frame while a directional key is held down
        if (!restart && name == name && hasClip()) return;
        if (clips.find(name) == clips.end()) return;

        name_ = name;
        time = 0.f;
        index = 0;
        isFinished = false;
    }

    void Animator::update(float dt) {
        const Animation* clip = currentClip();
        if (!clip || isFinished || clip->frames.empty()) return;

        // Clamp minimum frameTime to 0.1ms to prevent infinite loops if frameTime <= 0
        const float step = std::max(clip->frameTime, 1e-4f);
        time += dt;

        // Loop rather than `if` so large `dt` spikes advance the exact number of frames
        while (time >= step) {
            time -= step;

            if (index + 1 < clip->frames.size()) {
                ++index;
            }
            else if (clip->loop) {
                index = 0;
            }
            else {
                isFinished = true;
                break;
            }
        }
    }

    int Animator::frame() const {
        const Animation* clip = currentClip();
        if (!clip || clip->frames.empty()) return 0;
        return clip->frames[index];
    }
}  
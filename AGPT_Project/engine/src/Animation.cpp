#include <xe/Animation.h>
#include <algorithm>
#include <utility>

namespace xe {

    const Animation* Animator::currentClip() const {
        if (activeClipName.empty()) return nullptr;
        const auto found = clips.find(activeClipName);
        return (found != clips.end()) ? &found->second : nullptr;
    }

    void Animator::add(const std::string& clipName, Animation animation) {
        clips[clipName] = std::move(animation);

        // Reset playback only if the currently active clip was replaced
        if (clipName == activeClipName) {
            elapsedTime = 0.f;
            frameIndex = 0;
            finished = false;
        }
    }

    void Animator::play(const std::string& clipName, bool restart) {
        // Avoid restarting from frame 0 every tick while a movement key is held down
        if (!restart && clipName == activeClipName && hasClip()) return;
        if (clips.find(clipName) == clips.end()) return;

        activeClipName = clipName;
        elapsedTime = 0.f;
        frameIndex = 0;
        finished = false;
    }

    void Animator::update(float dt) {
        const Animation* clip = currentClip();
        if (!clip || finished || clip->frames.empty()) return;

        // Clamp minimum duration to 0.1ms to prevent infinite loops if frameTime <= 0
        const float frameDuration = std::max(clip->frameTime, 1e-4f);
        elapsedTime += dt;

        // Loop so large `dt` spikes advance the exact number of elapsed frames
        while (elapsedTime >= frameDuration) {
            elapsedTime -= frameDuration;

            if (frameIndex + 1 < clip->frames.size()) {
                ++frameIndex;
            }
            else if (clip->loop) {
                frameIndex = 0;
            }
            else {
                finished = true;
                break;
            }
        }
    }

    int Animator::frame() const {
        const Animation* clip = currentClip();
        if (!clip || clip->frames.empty()) return 0;
        return clip->frames[frameIndex];
    }

}  
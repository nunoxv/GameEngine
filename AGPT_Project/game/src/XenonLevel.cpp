#include "XenonLevel.h"

#include <cstdint>
#include <string>
#include <vector>
#include <xe/Engine.h>
#include <xe/InputManager.h>
#include <xe/ParallaxLayer.h>
#include <xe/Renderer.h>
#include <xe/ResourceManager.h>
#include "Actors.h"
#include "GameAssets.h"

namespace {

    // Stateless 2D spatial hash: produces deterministic values per (x, y) pixel
    // so opposite tile edges wrap seamlessly when rendered with OpenGL GL_REPEAT.
    std::uint32_t hash2(std::uint32_t x, std::uint32_t y, std::uint32_t seed) {
        std::uint32_t h = x * 374761393u + y * 668265263u + seed * 2246822519u;
        h = (h ^ (h >> 13)) * 1274126177u;
        return h ^ (h >> 16);
    }

    // Procedural fallback layer 0 (opaque): deep-space backdrop with dim distant stars
    void fillDeepSpace(std::vector<unsigned char>& px) {
        for (int y = 0; y < 256; ++y) {
            for (int x = 0; x < 256; ++x) {
                const std::uint32_t h = hash2(x, y, 1);
                const auto noise = static_cast<unsigned char>(h & 7);
                const size_t i = (static_cast<size_t>(y) * 256 + x) * 4;

                px[i + 0] = static_cast<unsigned char>(4 + noise);
                px[i + 1] = static_cast<unsigned char>(6 + noise);
                px[i + 2] = static_cast<unsigned char>(22 + noise * 2);
                px[i + 3] = 255;

                if ((h >> 8) % 350 == 0) {
                    px[i + 0] = px[i + 1] = px[i + 2] = static_cast<unsigned char>(90 + (h >> 20) % 70);
                }
            }
        }
    }
}  // namespace

void XenonLevel::onLoad() {
    auto& res = engine().resources();

    // Helper to load a BMP via ResourceManager and slice it into a SpriteSheet grid
    auto loadSheet = [&](const SheetInfo& info) {
        return std::make_shared<xe::SpriteSheet>(res.texture(info.file), info.cols, info.rows);
        };

    assets_.ship = loadSheet(ShipSheet);
    assets_.missile = loadSheet(MissileSheet);
    assets_.loner = loadSheet(LonerSheet);
    assets_.rusher = loadSheet(RusherSheet);
    assets_.enemyShot = loadSheet(EnemyShotSheet);
    assets_.explosion = xe::SpriteSheet::fromFrameSize(
        res.texture(ExplosionFile), ExplosionFrameSize, ExplosionFrameSize);

    // Inside XenonLevel::onLoad(), right after loading assets_.explosion:
    assets_.blocks = xe::SpriteSheet::fromFrameSize(
        res.texture(BlocksFile), BlockTileSize, BlockTileSize);

    // Rocks
    for (float y = 80.f; y < 650.f; y += 300.f) {
        spawnRockCluster(y);
    }
    // Two parallax layers scrolling at different speeds (40 px/s far vs. 130 px/s near).
    // Uses BMP files from assets/ if present, otherwise generates seamless procedural textures.
    const xe::TextureOptions repeatOpaque{/*repeat=*/true, /*magentaColorKey=*/false };

    auto bg0 = res.assetExists(GalaxyBackground)
        ? res.texture(GalaxyBackground, repeatOpaque)
        : res.generatedTexture("bg0", 256, 256, fillDeepSpace, repeatOpaque);

    spawn<xe::ParallaxLayer>(bg0, 40.f, zorder::Back0, 2.f);
    spawnShip();
    refreshTitle();
}

void XenonLevel::spawnShip() {
    const glm::vec2 vp = engine().renderer().viewportSize();
    Ship* s = spawn<Ship>(glm::vec2(vp.x * 0.5f, vp.y - 100.f));
    shipId = s->id();
}

Ship* XenonLevel::ship() {
    // Returns nullptr safely if the ship has been destroyed and removed from the level
    return dynamic_cast<Ship*>(find(shipId));
}

void XenonLevel::onUpdate(float dt) {
    if (engine().input().wasPressed("quit")) {
        engine().quit();
        return;
    }

    const glm::vec2 vp = engine().renderer().viewportSize();

    // Periodically spawn Loners entering from either the left or right edge
    lonerTimer -= dt;
    if (lonerTimer <= 0.f) {
        lonerTimer = randomFloat(3.5f, 6.f);
        spawn<Loner>(randomFloat(60.f, vp.y * 0.4f), randomBool());
    }

    // Periodically spawn Rushers diving vertically from the top edge
    rusherTimer -= dt;
    if (rusherTimer <= 0.f) {
        rusherTimer = randomFloat(1.2f, 2.6f);
        spawn<Rusher>(randomFloat(40.f, vp.x - 40.f));
    }

    // Handle delayed player respawn after death
    if (respawnTimer > 0.f) {
        respawnTimer -= dt;
        if (respawnTimer <= 0.f) {
            spawnShip();
        }
    }

    rockTimer -= dt;
    if (rockTimer <= 0.f)
    {
        rockTimer = randomFloat(2.0f, 2.5f);
        spawnRockCluster(-200.f);
    }
}

void XenonLevel::addScore(int points) {
    score += points;
    refreshTitle();
}

void XenonLevel::onShipDestroyed() {
    if (--lives <= 0) {
        // Reset run on Game Over
        lives = 3;
        score = 0;
    }
    respawnTimer = 2.f;
    refreshTitle();
}

void XenonLevel::refreshTitle() {
    engine().setWindowTitle("Xenon 2000 | Score " + std::to_string(score) +
        " | Lives " + std::to_string(lives));
}

float XenonLevel::randomFloat(float lo, float hi) {
    return std::uniform_real_distribution<float>(lo, hi)(rng_);
}

bool XenonLevel::randomBool() {
    return randomFloat(0.f, 1.f) < 0.5f;
}

void XenonLevel::spawnRockCluster(float y) {
    constexpr float kTile = 48.f;        // 32 px tile * 1.5 scale
    constexpr float kRockSpeed = 130.f;  // Faster than galaxy2.bmp (40 px/s) for parallax
    const float vpX = engine().renderer().viewportSize().x;

    // Alternate left and right shelves so the player always has a wide S-curve corridor
    static bool leftSide = true;
    const bool onLeft = leftSide;
    leftSide = !leftSide;

    const int startRow = randomBool() ? 42 : 43;                     // 42 includes the rounded top cap
    const int rows = std::uniform_int_distribution<int>(3, 4)(rng_); // 144..192 px tall
    const int cols = std::uniform_int_distribution<int>(3, 4)(rng_); // 144..192 px wide

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            // Reuse Cols 5..2 (all magenta-keyed) for both walls; mirror horizontally on the left
            const int tileCol = 5 - c;
            const int tileIndex = (startRow + r) * 16 + tileCol;

            const float x = onLeft
                ? (kTile * 0.5f + c * kTile)
                : (vpX - kTile * 0.5f - c * kTile);

            spawn<Rock>(glm::vec2(x, y + r * kTile), tileIndex, kRockSpeed, /*flipX=*/onLeft);
        }
    }
}
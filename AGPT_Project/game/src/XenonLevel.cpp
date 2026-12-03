#include "XenonLevel.h"

#include <memory>
#include <string>
#include <xe/Engine.h>
#include <xe/InputManager.h>
#include <xe/ParallaxLayer.h>
#include <xe/Renderer.h>
#include <xe/ResourceManager.h>
#include "Actors.h"
#include "GameAssets.h"

void XenonLevel::onLoad() {
    auto& res = engine().resources();

    auto loadSheet = [&](const SheetInfo& info) {
        return std::make_shared<xe::SpriteSheet>(res.texture(info.file), info.cols, info.rows);
    };

    assetsToUse.ship = loadSheet(ShipSheet);
    assetsToUse.missile = loadSheet(MissileSheet);
    assetsToUse.loner = loadSheet(LonerSheet);
    assetsToUse.rusher = loadSheet(RusherSheet);
    assetsToUse.enemyShot = loadSheet(EnemyShotSheet);
    assetsToUse.explosion = xe::SpriteSheet::frameSize(
        res.texture(ExplosionFile), ExplosionFrameSize, ExplosionFrameSize);
    assetsToUse.blocks = xe::SpriteSheet::frameSize(
        res.texture(BlocksFile), BlockTileSize, BlockTileSize);

    for (float y = 80.f; y < 650.f; y += 300.f) {
        spawnRockCluster(y);
    }

    const xe::TextureOptions repeatOpaque{true,false };
    auto bg0 = res.texture(GalaxyBackground, repeatOpaque);

    addActor(std::make_unique<xe::ParallaxLayer>(*this, bg0, 40.f, zorder::Back0, 2.f));
    spawnShip();
    refreshTitle();
}

void XenonLevel::spawnShip() {
    const glm::vec2 vp = engine().renderer().viewportSize();
    auto* s = static_cast<Ship*>(addActor(
        std::make_unique<Ship>(*this, glm::vec2(vp.x * 0.5f, vp.y - 100.f))));
    shipId = s->id();
}

Ship* XenonLevel::ship() {
    return dynamic_cast<Ship*>(find(shipId));
}

void XenonLevel::onUpdate(float dt) {
    if (engine().input().wasPressed("quit")) {
        engine().quit();
        return;
    }

    const glm::vec2 vp = engine().renderer().viewportSize();

    lonerTimer -= dt;
    if (lonerTimer <= 0.f) {
        lonerTimer = randomFloat(3.5f, 6.f);
        addActor(std::make_unique<Loner>(*this, randomFloat(60.f, vp.y * 0.4f), randomBool()));
    }

    rusherTimer -= dt;
    if (rusherTimer <= 0.f) {
        rusherTimer = randomFloat(1.2f, 2.6f);
        addActor(std::make_unique<Rusher>(*this, randomFloat(40.f, vp.x - 40.f)));
    }

    if (respawnTimer > 0.f) {
        respawnTimer -= dt;
        if (respawnTimer <= 0.f) {
            spawnShip();
        }
    }

    rockTimer -= dt;
    if (rockTimer <= 0.f) {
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
        lives = 3;
        score = 0;
    }
    respawnTimer = 2.f;
    refreshTitle();
}

void XenonLevel::refreshTitle() {
    engine().setWindowTitle("Xenon 2000 | Score " + std::to_string(score) + " | Lives " + std::to_string(lives));
}

float XenonLevel::randomFloat(float lo, float hi) {
    return std::uniform_real_distribution<float>(lo, hi)(rng_);
}

bool XenonLevel::randomBool() {
    return std::bernoulli_distribution{ 0.5 }(rng_);
}

void XenonLevel::spawnRockCluster(float y) {
    constexpr float kTile = 48.f;        // 32 px tile * 1.5 scale
    constexpr float kRockSpeed = 130.f;  // Faster than bg0 (40 px/s) for parallax depth
    const float vpX = engine().renderer().viewportSize().x;

    // Alternate sides so canyon shelves form a navigable corridor down the middle
    static bool leftSide = true;
    const bool onLeft = leftSide;
    leftSide = !leftSide;

    const int startRow = randomBool() ? 42 : 43;
    const int rows = std::uniform_int_distribution<int>(3, 4)(rng_);
    const int cols = std::uniform_int_distribution<int>(3, 4)(rng_);

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            // Cols 5..2 use magenta-keyed tiles; mirror horizontally on the left wall
            const int tileCol = 5 - c;
            const int tileIndex = (startRow + r) * 16 + tileCol;

            const float x = onLeft
                ? (kTile * 0.5f + c * kTile)
                : (vpX - kTile * 0.5f - c * kTile);

            addActor(std::make_unique<Rock>(
                *this, glm::vec2(x, y + r * kTile), tileIndex, kRockSpeed, onLeft));
        }
    }
}
#pragma once

#include <cstdint>

struct SheetInfo {
    const char* file;
    int cols;
    int rows;
};

// Sprite Sheets 
inline constexpr SheetInfo kShipSheet{ "Ship1.bmp", 7, 1 };      
inline constexpr int kShipIdleFrame = 3;                       
inline constexpr SheetInfo kMissileSheet{ "missile.bmp", 4, 4 };  
inline constexpr int kMissileRow0Frames = 4;
inline constexpr SheetInfo kLonerSheet{ "LonerA.bmp", 4, 4 };
inline constexpr SheetInfo kRusherSheet{ "rusher.bmp", 4, 6 };
inline constexpr SheetInfo kEnemyShotSheet{ "EnWeap6.bmp", 4, 1 };
inline constexpr const char* kExplosionFile = "explode64.bmp";  
inline constexpr int kExplosionFrameSize = 64;

// scrolling background BMPs 
inline constexpr const char* kBackground0File = "galaxy2.bmp";
inline constexpr const char* kBackground1File = "GAStarfield.bmp";
inline constexpr const char* kBlocksFile = "Blocks.bmp";       // 32x32 rock canyon tiles
inline constexpr int kBlockTileSize = 32;

// Box2D Collision Category Bitmasks 
namespace cat {
    inline constexpr std::uint16_t Ship = 0x0001;
    inline constexpr std::uint16_t ShipSensor = 0x0002;
    inline constexpr std::uint16_t Missile = 0x0004;
    inline constexpr std::uint16_t Enemy = 0x0008;
    inline constexpr std::uint16_t EnemyShot = 0x0010;
    inline constexpr std::uint16_t All = 0xFFFF;
}  

// Render Sorting Layers 
namespace zorder {
    inline constexpr int Back0 = -20;  // Distant slow-scrolling parallax layer
    inline constexpr int Back1 = -10;  // Closer fast-scrolling parallax layer
    inline constexpr int Enemy = 0;  // Loners and Rushers
    inline constexpr int Shot = 2;  // Player missiles and enemy projectiles
    inline constexpr int Ship = 5;  // Player spaceship
    inline constexpr int Fx = 10;  // Explosions drawn on top of everything
    inline constexpr int Rocks = -5;
}
#include <exception>
#include <iostream>
#include <memory>
#include <xe/Engine.h>
#include <xe/InputManager.h>
#include "XenonLevel.h"

int main() {
    try {
        xe::EngineConfig config;
        config.title = "Xenon 2000 Clone";
        config.width = 640;
        config.height = 480;
        config.assetsDir = XENON_ASSETS_DIR;

        // Construct the engine on the stack; RAII guarantees automatic cleanup on exit
        xe::Engine engine(config);

        // Gameplay actors 
        using xe::GamepadAxis;
        using xe::GamepadButton;
        using xe::Key;

        auto& input = engine.input();
        input.bindAxis("move_x", { Key::Left, Key::A }, { Key::Right, Key::D }, GamepadAxis::LeftX);
        input.bindAxis("move_y", { Key::Up, Key::W }, { Key::Down, Key::S }, GamepadAxis::LeftY);
        input.bindAction("fire", { Key::Space }, { GamepadButton::South }); // Xbox 'A' / PlayStation 'X'
        input.bindAction("quit", { Key::Escape }, { GamepadButton::Start });

        engine.setLevel(std::make_unique<XenonLevel>(engine));
        return engine.run();

    }
    catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }
}
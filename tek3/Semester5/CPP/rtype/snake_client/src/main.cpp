/*
** Standalone Snake client leveraging the existing ECS engine
*/

#include "engine/Coordinator.hpp"
#include "game/core/InputState.hpp"
#include "renderer/RaylibRenderer.hpp"
#include "snake/SnakeGame.hpp"

#include <algorithm>
#include <unordered_map>

int main()
{
    renderer::Config         cfg{1920, 1080, "Snake (ECS)", 60};
    renderer::RaylibRenderer renderer(cfg);
    engine::Coordinator      coordinator;

    snake::SnakeGame game(coordinator, renderer, {});
    game.setId(0);

    constexpr float maxFrameTime = 0.25f;

    while (!renderer.shouldClose())
    {
        float dt = renderer.beginFrame();
        dt       = std::clamp(dt, 0.0f, maxFrameTime);

        if (renderer.isKeyDown(renderer::Key::Escape) || renderer.isControllerButtonDown(renderer::ControllerButton::ButtonB))
        {
            renderer.requestClose();
        }

        game::core::InputState input{};
        input.left  = renderer.isKeyDown(renderer::Key::Left)  || renderer.isKeyDown(renderer::Key::A) || renderer.getControllerAxisValue(0) < -0.4f || renderer.isControllerButtonDown(renderer::ControllerButton::ArrowLeft);
        input.right = renderer.isKeyDown(renderer::Key::Right) || renderer.isKeyDown(renderer::Key::D) || renderer.getControllerAxisValue(0) >  0.4f || renderer.isControllerButtonDown(renderer::ControllerButton::ArrowRight);
        input.up    = renderer.isKeyDown(renderer::Key::Up)    || renderer.isKeyDown(renderer::Key::W) || renderer.getControllerAxisValue(1) < -0.4f || renderer.isControllerButtonDown(renderer::ControllerButton::ArrowUp);
        input.down  = renderer.isKeyDown(renderer::Key::Down)  || renderer.isKeyDown(renderer::Key::S) || renderer.getControllerAxisValue(1) >  0.4f || renderer.isControllerButtonDown(renderer::ControllerButton::ArrowDown);
        input.shoot = renderer.isKeyDown(renderer::Key::Space) || renderer.getControllerAxisValue(5) > 0.4f;

        std::unordered_map<unsigned, game::core::InputState> inputs;
        inputs.emplace(0u, input);

        game.update(dt, inputs);

        renderer.clear(0x000000FF);
        game.render();
        renderer.endFrame();
    }

    return 0;
}

/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SnakeGame
*/

#include "snake/SnakeGame.hpp"

#include "game/component/IComponents.hpp"
#include "snake/component/Components.hpp"
#include "snake/scene/SnakeScene.hpp"
#include "snake/system/SnakeCollisionSystem.hpp"
#include "snake/system/SnakeInputSystem.hpp"
#include "snake/system/SnakeMovementSystem.hpp"

#include <memory>
#include <unordered_map>

namespace snake
{
    SnakeGame::SnakeGame(engine::Coordinator&                                                         ref,
                         renderer::IRenderer&                                                         renderer,
                         std::unordered_map<std::string, std::shared_ptr<engine::eventBus::EventBus>> knownBuses)
        : game::core::AGame(ref, renderer, std::move(knownBuses))
    {
        registerGameComponents();
        registerGameSystems();
        setGameSignatures();

        auto switchSceneFn = [this](int id) { this->switchScene(id); };
        auto snakeScene    = std::make_shared<scene::SnakeScene>(ref, renderer, _id, switchSceneFn);

        scenes.push_back(std::static_pointer_cast<game::scene::IScene>(snakeScene));

        currentScene    = scenes.front();
        _currentSceneID = 0;

        setGameStarted(true);

        if (currentScene->isEcsScene())
        {
            std::static_pointer_cast<game::scene::SceneECS>(currentScene)->loadAssets();
        }
    }

    void SnakeGame::registerGameComponents()
    {
        C.RegisterComponent<game::component::Transform2D>();
        C.RegisterComponent<game::component::Sprite>();

        C.RegisterComponent<snake::component::GridPosition>();
        C.RegisterComponent<snake::component::SnakeMetadata>();
        C.RegisterComponent<snake::component::FoodTag>();
        C.RegisterComponent<snake::component::ObstacleTag>();
        C.RegisterComponent<snake::component::Velocity>();
    }

    void SnakeGame::registerGameSystems()
    {
        C.RegisterSystem<SnakeCollisionSystem>(C);
        C.RegisterSystem<SnakeInputSystem>(C);
        C.RegisterSystem<SnakeMovementSystem>(C);
    }

    void SnakeGame::setGameSignatures()
    {
        engine::Signature sig;
        sig.reset();
        sig.set(C.GetComponentType<snake::component::GridPosition>(), true);
        sig.set(C.GetComponentType<snake::component::SnakeMetadata>(), true);
        C.SetSystemSignature<SnakeMovementSystem>(sig);

        sig.reset();
        sig.set(C.GetComponentType<snake::component::GridPosition>(), true);
        sig.set(C.GetComponentType<snake::component::SnakeMetadata>(), true);
        C.SetSystemSignature<SnakeInputSystem>(sig);

        sig.reset();
        sig.set(C.GetComponentType<snake::component::GridPosition>(), true);
        sig.set(C.GetComponentType<snake::component::SnakeMetadata>(), true);
        C.SetSystemSignature<SnakeCollisionSystem>(sig);
    }

    void SnakeGame::update(float dt, const game::core::InputState& in)
    {
        if (!currentScene)
            return;

        if (currentScene->isEcsScene())
        {
            std::unordered_map<unsigned, game::core::InputState> inputs;
            unsigned                                             idKey = (_id >= 0) ? static_cast<unsigned>(_id) : 0u;
            inputs[idKey]                                              = in;
            static_cast<game::scene::SceneECS&>(*currentScene).update(dt, inputs);
        }
        else
        {
            currentScene->update(dt, in);
        }
    }

    void SnakeGame::update(float dt, const std::unordered_map<unsigned, game::core::InputState>& in)
    {
        if (!currentScene)
            return;

        if (currentScene->isEcsScene())
        {
            static_cast<game::scene::SceneECS&>(*currentScene).update(dt, in);
        }
        else if (!in.empty())
        {
            currentScene->update(dt, in.begin()->second);
        }
        else
        {
            currentScene->update(dt, game::core::InputState{});
        }
    }

    void SnakeGame::render()
    {
        if (currentScene)
        {
            currentScene->render();
        }
    }

    void SnakeGame::switchScene(int sceneID)
    {
        if (sceneID != 0 || scenes.empty())
        {
            return;
        }

        currentScene    = scenes.front();
        _currentSceneID = 0;

        if (currentScene->isEcsScene())
        {
            std::static_pointer_cast<game::scene::SceneECS>(currentScene)->loadAssets();
        }
    }

    void SnakeGame::setId(int id)
    {
        game::core::AGame::setId(id);
        for (auto& scene : scenes)
        {
            if (scene->isEcsScene())
            {
                std::static_pointer_cast<game::scene::SceneECS>(scene)->setClientId(id);
            }
        }
    }
} // namespace snake

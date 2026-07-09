/*
** EPITECH PROJECT, 2024
** Renderer
** File description:
** Renderer.hpp
*/

#pragma once

#include "raylib.h"
#include "Player.hpp"
#include "Egg.hpp"
#include "GameState.hpp"
#include "Types.hpp"
#include "Animation.hpp"

#include <vector>
#include <map>

/**
 * @brief A class representing the Renderer for the Zappy game.
 */
class Renderer
{
    public:
        Renderer(GameState *gameState);
        ~Renderer();

        void run();

    private:
        bool running = true;

        float timer = 0.0f;
        Camera camera;
        GameState *gameState;
        std::vector<Model> models;
        std::vector<Texture2D> images;
        std::vector<Music> musics;
        MusicEnum currentMusic = CAT;
        Language currentLanguage = Language::EN;
        std::map<std::string, std::map<Language, std::string>> translations;
        Font font;

        const int windowWidth = 1920;
        const int windowHeight = 1080;
        int gridWidth = 0;
        int gridHeight = 0;
        const float blockSize = 2.0f;

        CameraModeEnum cameraMode = ORBITAL;
        float cameraYaw = 0.0f;
        float cameraPitch = 0.0f;
        const float cameraSpeed = 0.2f;
        const float cameraSensitivity = 0.0012f;

        void getLogs();
        void loadModels();
        void loadImages();
        void loadMusics();
        void loadTranslations();
        const std::string& tr(const std::string& key);
        void setMusic(MusicEnum music);
        bool handleEvents();
        void draw();
        void drawTiles();
        void drawPlayers();
        void drawHud();
        void drawInventory();
        void drawPauseMenu();
        void drawLogs();
        void drawSelectedTile();
        void drawTileInventory();
        void drawCrosshair();
        void drawPlayersList();
        void handleTileSelection();
        void drawAnimations();
        void drawWinner();
        void drawEggs();
        void updateCamera();
        void switchCameraMode();
        void updateFreeCameraMode();
        void loadAnimationFrames();
        void loadAnimation(float x, float y, std::vector<std::string> animationFiles);
        void spawnAnimation(float x, float y, const std::vector<Texture2D>& frames);

        int selectedPlayerId = -1;
        int selectedTeam = 0;
        int selectedPlayer = 0;
        Vector2 selectedTile = {-1.0f, -1.0f};
        bool teamDropdownEdit = false;
        bool playerDropdownEdit = false;
        bool showLogs = false;
        bool showPlayersList = false;

        bool menuOpen = false;
        bool optionsOpen = false;
        bool musicMenuOpen = false;
        bool tileSelection = false;
        int selectedMusicIndex = 1;
        int selectedLanguageIndex = 0; // 0 = EN, 1 = FR
        bool musicMuted = false;
        float musicVolume = 1.0f;
        float prevMusicVolume = 1.0f;

        std::vector<std::string> renderedLogs;

        std::vector<std::string> gustFiles = {
            "gust_0.png", "gust_1.png", "gust_2.png",
            "gust_3.png", "gust_4.png", "gust_5.png",
            "gust_6.png", "gust_7.png", "gust_8.png",
            "gust_9.png", "gust_10.png", "gust_11.png"
        };
        std::vector<std::string> explosionFiles = {
            "explosion_0.png", "explosion_1.png", "explosion_2.png",
            "explosion_3.png", "explosion_4.png", "explosion_5.png",
            "explosion_6.png", "explosion_7.png", "explosion_8.png",
            "explosion_9.png", "explosion_10.png", "explosion_11.png",
            "explosion_12.png", "explosion_13.png"
        };
        std::vector<std::string> sweepFiles = {
            "sweep_0.png", "sweep_1.png", "sweep_2.png",
            "sweep_3.png", "sweep_4.png", "sweep_5.png",
            "sweep_6.png", "sweep_7.png"
        };
        std::vector<Texture2D> gustFrames;
        std::vector<Texture2D> explosionFrames;
        std::vector<Texture2D> sweepFrames;
        struct AnimationInstance {
            const std::vector<Texture2D>* frames;
            float frameTime;
            float timer = 0.0f;
            int currentFrame = 0;
            int frameCount = 0;
            bool finished = false;
            Vector2 position;
        };

        std::vector<AnimationInstance> activeAnimations;

        // std::vector<std::unique_ptr<Animation>> animations;
};

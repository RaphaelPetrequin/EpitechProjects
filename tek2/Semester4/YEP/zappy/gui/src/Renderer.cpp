/*
** EPITECH PROJECT, 2024
** Renderer
** File description:
** Renderer.cpp
*/

#include "Renderer.hpp"
#include "raymath.h"

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wstringop-overflow"
#define RAYGUI_IMPLEMENTATION
#include "Raygui.hpp"
#pragma GCC diagnostic pop

#include "Types.hpp"
#include "Usage.hpp"

#include <algorithm>

#define IN_MENU (menuOpen || optionsOpen || musicMenuOpen || tileSelection)

void FileLogCallback(int logLevel, const char *text, va_list args)
{
    if (logLevel < LOG_WARNING)
        return;
    static FILE *logFile = fopen("raylib.log", "a");
    if (!logFile) return;
    vfprintf(logFile, text, args);
    fprintf(logFile, "\n");
    fflush(logFile);
}

/**
 * @brief Constructor for the Renderer class.
 *
 * Initializes the camera and loads the models for the Renderer.
 */
Renderer::Renderer(GameState *gameState)
{
    this->gameState = gameState;
    camera = { 0 };

    SetTraceLogLevel(LOG_WARNING);
    SetTraceLogCallback(FileLogCallback);
    InitWindow(1920, 1080, "Zappy Renderer");
    SetTargetFPS(60);

    camera.position = (Vector3) { -10.0f, 10.0f, -10.0f };
    camera.target = (Vector3) { 0.0f, -1.0f, 0.0f };
    camera.up = (Vector3) { 0.0f, 1.0f, 0.0f };
    camera.fovy = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;

    loadModels();
    loadImages();

    font = LoadFont("assets/fonts/minecraft.ttf");
    if (font.texture.id == 0) font = LoadFont("gui/assets/fonts/minecraft.ttf");

    loadAnimationFrames();

    InitAudioDevice();
    loadMusics();
    setMusic(currentMusic);

    loadTranslations();

    HideCursor();
}

/**
 * @brief Destructor for the Renderer class.
 *
 * Unloads the models and closes the window.
 */
Renderer::~Renderer()
{
    for (Model& model : models) UnloadModel(model);
    for (Texture2D& image : images) UnloadTexture(image);
    for (Texture2D& image : gustFrames) UnloadTexture(image);
    for (Texture2D& image : sweepFrames) UnloadTexture(image);
    for (Texture2D& image : explosionFrames) UnloadTexture(image);
    for (size_t i = 1; i < musics.size(); ++i) UnloadMusicStream(musics[i]);

    CloseAudioDevice();
    UnloadFont(font);
    CloseWindow();
}

/**
 * @brief Retrieves logs from the game state and updates the rendered logs.
 *
 * Pops logs from the game's log queue and adds them to the rendered logs vector.
 * If the number of logs exceeds 10, it removes the oldest log.
 */
void Renderer::getLogs()
{
    while (auto logOpt = gameState->logQueue.try_pop())
    {
        if (renderedLogs.size() >= 15)
        {
            renderedLogs.erase(renderedLogs.begin());
        }
        renderedLogs.push_back(*logOpt);
    }
}

/**
 * @brief Runs the Renderer application.
 *
 * The main loop updates the camera and draws the scene until the window is closed.
 */
void Renderer::run()
{
    while (running)
    {
        getLogs();
        if (!handleEvents())
        {
            running = false;
        }
        updateCamera();
        draw();
    }
}

/**
 * @brief Handles user input events.
 *
 * Processes key presses, mouse clicks, and other input events to control the game state.
 * Toggles menus, camera modes, and tile selection based on user input.
 *
 * @return true if the application should continue running, false if it should exit.
 */
bool Renderer::handleEvents()
{
    if (IsKeyPressed(KEY_ESCAPE))
    {
        if (tileSelection)
        {
            tileSelection = false;
        }
        else
        {
            menuOpen = !menuOpen;
            optionsOpen = false;
            musicMenuOpen = false;
        }
        if (IN_MENU)
        {
            EnableCursor();
            HideCursor();
        }
        else if (cameraMode == FREE)
        {
            DisableCursor();
        }
        else
        {
            HideCursor();
        }
    }
    else if (WindowShouldClose())
    {
        return false;
    }
    if (currentMusic != SILENT && musics[currentMusic].ctxData != nullptr)
    {
        UpdateMusicStream(musics[currentMusic]);
    }
    if (!IN_MENU)
    {
        if (IsKeyPressed(KEY_F5))
        {
            switchCameraMode();
        }
        if (IsKeyPressed(KEY_T))
        {
            showLogs = !showLogs;
        }
        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            handleTileSelection();
        }
        if (IsKeyPressed(KEY_TAB))
        {
            showPlayersList = true;
        }
        if (IsKeyReleased(KEY_TAB))
        {
            showPlayersList = false;
        }
    }
    else
    {
        showPlayersList = false;
    }
    if (IsKeyPressed(KEY_E))
    {
        tileSelection = !tileSelection;
    }

    return true;
}

/**
 * @brief Draws the Renderer scene.
 *
 * Clears the background, begins 3D mode, draws the models and grid, and ends drawing.
 */
void Renderer::draw()
{
    BeginDrawing();
    ClearBackground((Color){180, 220, 255, 255});
    BeginMode3D(camera);
    drawPlayers();
    drawEggs();
    drawTiles();
    drawAnimations();
    drawSelectedTile();
    EndMode3D();
    GuiSetFont(font);
    drawHud();
    drawInventory();
    drawPauseMenu();
    drawLogs();
    drawTileInventory();
    drawCrosshair();
    drawPlayersList();
    drawWinner();
    EndDrawing();
}

/**
 * @brief Updates the camera settings.
 *
 * Updates the camera based on user input and sets it to orbital mode.
 */
void Renderer::updateCamera()
{
    switch (cameraMode)
    {
        case LOCKED:
            break;
        case ORBITAL:
        {
            float centerX = (gameState->width * 5 * 0.4f) / 2.0f;
            float centerZ = (gameState->height * 5 * 0.4f) / 2.0f;
            camera.target = (Vector3) { centerX, 0.0f, centerZ };
            UpdateCamera(&camera, CAMERA_ORBITAL);
            break;
        }
        case FREE:
            updateFreeCameraMode();
            break;
        default:
            break;
    }
}

/**
 * @brief Switches the camera mode between ORBITAL, FREE, and LOCKED.
 **/
void Renderer::switchCameraMode()
{
    if (cameraMode == ORBITAL)
    {
        cameraMode = FREE;
        Vector3 dir = Vector3Subtract(camera.target, camera.position);
        float radius = sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        cameraYaw = atan2f(dir.x, dir.z);
        cameraPitch = asinf(dir.y / radius);
        DisableCursor();
    }
    else if (cameraMode == FREE)
    {
        cameraMode = LOCKED;
        EnableCursor();
        HideCursor();
    }
    else
    {
        cameraMode = ORBITAL;
        camera.position = (Vector3) { -10.0f, 10.0f, -10.0f };
        camera.up = (Vector3) { 0.0f, 1.0f, 0.0f };
        camera.fovy = 45.0f;
        camera.projection = CAMERA_PERSPECTIVE;
    }
}

/**
 * @brief Updates the camera in free camera mode.
 */
void Renderer::updateFreeCameraMode()
{

    Vector3 forward = { sinf(cameraYaw), 0.0f, cosf(cameraYaw) };
    Vector3 right = { cosf(cameraYaw), 0.0f, -sinf(cameraYaw) };
    Vector3 delta = { 0.0f, 0.0f, 0.0f };

    if (IsKeyDown(KEY_W)) { delta.x += forward.x * cameraSpeed; delta.z += forward.z * cameraSpeed; }
    if (IsKeyDown(KEY_A)) { delta.x += right.x * cameraSpeed;   delta.z += right.z * cameraSpeed; }
    if (IsKeyDown(KEY_S)) { delta.x -= forward.x * cameraSpeed; delta.z -= forward.z * cameraSpeed; }
    if (IsKeyDown(KEY_D)) { delta.x -= right.x * cameraSpeed;   delta.z -= right.z * cameraSpeed; }
    if (IsKeyDown(KEY_SPACE)) delta.y += cameraSpeed;
    if (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT)) delta.y -= cameraSpeed;

    camera.position.x += delta.x;
    camera.position.y += delta.y;
    camera.position.z += delta.z;

    if (IN_MENU)
    {
        return;
    }

    Vector2 mouseDelta = GetMouseDelta();
    float sensitivity = 0.0008f;
    cameraYaw   -= mouseDelta.x * sensitivity;
    cameraPitch -= mouseDelta.y * sensitivity;
    if (cameraPitch > 1.5f) cameraPitch = 1.5f;
    if (cameraPitch < -1.5f) cameraPitch = -1.5f;
    float radius = 1.0f;
    Vector3 lookDir = { cosf(cameraPitch) * sinf(cameraYaw), sinf(cameraPitch), cosf(cameraPitch) * cosf(cameraYaw) };
    camera.target.x = camera.position.x + lookDir.x * radius;
    camera.target.y = camera.position.y + lookDir.y * radius;
    camera.target.z = camera.position.z + lookDir.z * radius;
}

/**
 * @brief Loads the 3D models used in the Renderer.
 *
 * Loads the grass, stone, and steve models from files and sets their textures.
 */
void Renderer::loadModels()
{
    std::string folder = "assets/models/";
    Model steve = LoadModel((folder + "steve.glb").c_str());

    if (steve.meshCount == 0 || steve.meshes == nullptr)
    {
        folder = "gui/assets/models/";
        steve = LoadModel((folder + "steve.glb").c_str());
    }
    Model grass = LoadModel((folder + "grass.glb").c_str());
    Model pig = LoadModel((folder + "pig.glb").c_str());
    Model stone = LoadModel((folder + "stone.glb").c_str());
    Model coal = LoadModel((folder + "coal.glb").c_str());
    Model iron = LoadModel((folder + "iron.glb").c_str());
    Model redstone = LoadModel((folder + "redstone.glb").c_str());
    Model lapis = LoadModel((folder + "lapis.glb").c_str());
    Model emerald = LoadModel((folder + "emerald.glb").c_str());
    Model diamond = LoadModel((folder + "diamond.glb").c_str());
    Model flower = LoadModel((folder + "flower.glb").c_str());

    models = { steve, grass, pig, stone, coal, iron, redstone, lapis, emerald, diamond, flower };
}

/**
 * @brief Loads the images used in the Renderer.
 *
 * Loads the images for the renderer.
 */
void Renderer::loadImages()
{
    std::string folder = "assets/textures/";
    Texture2D testTexture = LoadTexture((folder + "bar.png").c_str());
    if (testTexture.id == 0) folder = "gui/assets/textures/";
    images.push_back(LoadTexture((folder + "bar.png").c_str()));
    images.push_back(LoadTexture((folder + "xp.png").c_str()));
    images.push_back(LoadTexture((folder + "heart.png").c_str()));
    images.push_back(LoadTexture((folder + "pork.png").c_str()));
    images.push_back(LoadTexture((folder + "coal.png").c_str()));
    images.push_back(LoadTexture((folder + "iron.png").c_str()));
    images.push_back(LoadTexture((folder + "redstone.png").c_str()));
    images.push_back(LoadTexture((folder + "lapis.png").c_str()));
    images.push_back(LoadTexture((folder + "emerald.png").c_str()));
    images.push_back(LoadTexture((folder + "diamond.png").c_str()));
    images.push_back(LoadTexture((folder + "tile.png").c_str()));
    images.push_back(LoadTexture((folder + "crosshair.png").c_str()));
    images.push_back(LoadTexture((folder + "netherite_pickaxe.png").c_str()));
    images.push_back(LoadTexture((folder + "netherite_sword.png").c_str()));
    images.push_back(LoadTexture((folder + "victory.png").c_str()));
}

void Renderer::loadAnimationFrames()
{
    std::string folder = "assets/animations/";

    Texture2D testTexture = LoadTexture((folder + "explosion.png").c_str());
    if (testTexture.id == 0) folder = "gui/assets/animations/";

    for (const auto& file : gustFiles)
        gustFrames.push_back(LoadTexture((folder + file).c_str()));
    for (const auto& file : explosionFiles)
        explosionFrames.push_back(LoadTexture((folder + file).c_str()));
    for (const auto& file : sweepFiles)
        sweepFrames.push_back(LoadTexture((folder + file).c_str()));
}

void Renderer::loadMusics()
{
    musics.clear();
    musics.push_back({0}); // SILENT: dummy Music struct
    std::string folder = "assets/musics/";

    Music cat = LoadMusicStream((folder + "cat.ogg").c_str());
    if (cat.ctxData == nullptr) {
        folder = "gui/assets/musics/";
        cat = LoadMusicStream((folder + "cat.ogg").c_str());
    }
    if (cat.ctxData == nullptr) std::cerr << "Failed to load cat.ogg\n";
    musics.push_back(cat);

    Music far = LoadMusicStream((folder + "far.ogg").c_str());
    if (far.ctxData == nullptr) std::cerr << "Failed to load far.ogg\n";
    musics.push_back(far);

    Music stal = LoadMusicStream((folder + "stal.ogg").c_str());
    if (stal.ctxData == nullptr) std::cerr << "Failed to load stal.ogg\n";
    musics.push_back(stal);
}

void Renderer::loadTranslations()
{
    translations["continue"][Language::EN] = "Continue";
    translations["continue"][Language::FR] = "Continuer";
    translations["exit"][Language::EN] = "Exit";
    translations["exit"][Language::FR] = "Quitter";
    translations["language"][Language::EN] = "Language";
    translations["language"][Language::FR] = "Langue";
    translations["back"][Language::EN] = "Back";
    translations["back"][Language::FR] = "Retour";
    translations["mute"][Language::EN] = "Mute";
    translations["mute"][Language::FR] = "Muet";
    translations["no focus"][Language::EN] = "No focus";
    translations["no focus"][Language::FR] = "Aucun focus";
}

const std::string& Renderer::tr(const std::string& key)
{
    auto it = translations.find(key);
    if (it != translations.end())
    {
        auto jt = it->second.find(currentLanguage);
        if (jt != it->second.end())
            return jt->second;
    }
    static std::string empty = "";
    return empty;
}

void Renderer::setMusic(MusicEnum music)
{
    if (musics[currentMusic].ctxData != nullptr)
    {
        StopMusicStream(musics[currentMusic]);
    }
    currentMusic = music;
    if (currentMusic != SILENT && musics[currentMusic].ctxData != nullptr)
    {
        SeekMusicStream(musics[currentMusic], 0.0f);
        PlayMusicStream(musics[currentMusic]);
        SetMusicVolume(musics[currentMusic], musicVolume);
    }
}

// void Renderer::loadAnimation(float x, float y, std::vector<std::string> animationFiles)
// {
//     float tileSize = 0.4f;
//     float tileSpan = 5 * tileSize + 0.05f;
//     float centerX = (x * tileSpan + (5 * tileSize) / 2.0f) - 0.5f;
//     float centerZ = (y * tileSpan + (5 * tileSize) / 2.0f) - 0.5f;
//     animations.push_back(std::make_unique<Animation>(animationFiles, 0.08f, Vector2{centerX, centerZ}));
// }

/**
 * @brief Draws the grid of blocks in the Renderer.
 *
 * Iterates through the grid dimensions and draws grass models at each block position.
 */
void Renderer::drawTiles()
{
    for (Tile& tile : gameState->tiles)
    {
        tile.display(models);
    }
}

/**
 * @brief Draws the players in the Renderer.
 *
 * Iterates through the list of players and displays each player model at their respective position.
 */
void Renderer::drawPlayers()
{
    for (const Player& player : gameState->players)
    {
        player.display(models[PLAYER]);
    }
}

/**
 * @brief Draws the HUD elements, including team and player dropdowns.
 *
 * Displays the team and player dropdowns, allowing the user to select a team and view players in that team.
 */
void Renderer::drawHud()
{
    std::vector<const Player*> filteredPlayers;
    for (const Player& player : gameState->players)
    {
        filteredPlayers.push_back(&player);
    }

    // Start with no focus
    static int selectedPlayerIndex = -1;
    int playerCount = filteredPlayers.size();

    // Centered at the top of the screen
    int screenWidth = GetScreenWidth();
    int labelWidth = 300;
    int labelHeight = 40;
    int arrowWidth = 40;
    int spacing = 10;

    int labelX = (screenWidth - labelWidth) / 2;
    int labelY = 20;
    int leftArrowX = labelX - arrowWidth - spacing;
    int rightArrowX = labelX + labelWidth + spacing;

    Rectangle leftArrow = { (float)leftArrowX, (float)labelY, (float)arrowWidth, (float)labelHeight };
    Rectangle labelRect = { (float)labelX, (float)labelY, (float)labelWidth, (float)labelHeight };
    Rectangle rightArrow = { (float)rightArrowX, (float)labelY, (float)arrowWidth, (float)labelHeight };

    // Left arrow
    if (GuiButton(leftArrow, "<"))
    {
        if (playerCount == 0)
        {
            selectedPlayerIndex = -1;
        }
        else if (selectedPlayerIndex == -1)
        {
            selectedPlayerIndex = playerCount - 1;
        }
        else if (selectedPlayerIndex == 0)
        {
            selectedPlayerIndex = -1;
        }
        else
        {
            selectedPlayerIndex--;
        }
    }
    // Right arrow
    if (GuiButton(rightArrow, ">"))
    {
        if (playerCount == 0)
        {
            selectedPlayerIndex = -1;
        }
        else if (selectedPlayerIndex == -1)
        {
            selectedPlayerIndex = 0;
        }
        else if (selectedPlayerIndex == playerCount - 1)
        {
            selectedPlayerIndex = -1;
        }
        else
        {
            selectedPlayerIndex++;
        }
    }

    // Label: show "No focus" or "ID - TEAM"
    std::string playerLabel = tr("no focus");
    if (playerCount > 0 && selectedPlayerIndex >= 0 && selectedPlayerIndex < playerCount)
    {
        const Player* p = filteredPlayers[selectedPlayerIndex];
        playerLabel = std::to_string(p->getId()) + " - " + p->getTeam();
        selectedPlayerId = p->getId();
    }
    else
    {
        selectedPlayerId = -1;
    }

    // Center the text in the labelRect
    float fontSize = 24.0f;
    Vector2 textSize = MeasureTextEx(font, playerLabel.c_str(), fontSize, 2);
    float textX = labelRect.x + (labelRect.width - textSize.x) / 2.0f;
    float textY = labelRect.y + (labelRect.height - textSize.y) / 2.0f;
    DrawTextEx(font, playerLabel.c_str(), {textX, textY}, fontSize, 2, BLACK);
}

/**
 * @brief Draws text with a border effect.
 *
 * This function draws text with a black border around it to enhance visibility.
 *
 * @param text The text to draw.
 * @param position The position to draw the text at.
 * @param fontSize The size of the font.
 * @param color The color of the text.
 * @param borderColor The color of the border.
 * @param font The font to use for drawing the text.
 */
void drawTextWithBorder(const char* text, Vector2 position, float fontSize, Color color, Color borderColor, Font font)
{
    for (int dx = -3; dx <= 3; ++dx)
    {
        for (int dy = -3; dy <= 3; ++dy)
        {
            if (dx != 0 || dy != 0)
            {
                DrawTextEx(font, text, (Vector2){(float)(position.x + dx), (float)(position.y + dy)}, fontSize, 2, borderColor);
            }
        }
    }

    DrawTextEx(font, text, (Vector2){position.x, position.y}, fontSize, 2, color);
}

/**
 * @brief Draws the inventory of the selected player.
 *
 * Displays the inventory items and their quantities for the currently selected player.
 */
void Renderer::drawInventory()
{
    if (selectedPlayerId == -1)
    {
        return;
    }

    const Player* player = nullptr;
    for (const Player& p : gameState->players)
    {
        if (p.getId() == selectedPlayerId)
        {
            player = &p;
            break;
        }
    }

    if (!player)
    {
        return;
    }

    // HUD elements
    DrawTexture(images[BAR], 588, 965, WHITE);
    DrawTextureEx(images[XP], (Vector2){443, 910}, 0.0f, 0.097f, WHITE);
    drawTextWithBorder(std::to_string(player->getLevel()).c_str(), (Vector2){951, 908}, 42, (Color){136, 250, 39, 255}, BLACK, font);
    DrawTextureEx(images[HEART], (Vector2){600, 895}, 0.0f, 0.06f, WHITE);

    // Define arrays for each resource
    const int resourceImages[7] = {PORK, COAL_ICON, IRON_ICON, REDSTONE_ICON, LAPIS_ICON, EMERALD_ICON, DIAMOND_ICON};
    const Vector2 resourcePos[7] = {
        {607, 980},   // PORK
        {685, 980},   // COAL
        {772, 985},   // IRON
        {850, 980},   // REDSTONE
        {1005, 980},  // LAPIS
        {1087, 980},  // EMERALD
        {1167, 980}   // DIAMOND
    };
    const float resourceScale[7] = {2.0f, 2.0f, 3.6f, 2.0f, 2.0f, 2.0f, 2.0f};
    const Vector2 textPos[7] = {
        {650, 1008},  // PORK
        {730, 1008},  // COAL
        {810, 1008},  // IRON
        {892, 1008},  // REDSTONE
        {1050, 1008}, // LAPIS
        {1125, 1008}, // EMERALD
        {1180, 1008}  // DIAMOND
    };
    const float textSize = 38.0f;

    for (int i = 0; i < 7; ++i)
    {
        int value = player->getInventory()[i];
        if (value > 0)
        {
            DrawTextureEx(images[resourceImages[i]], resourcePos[i], 0.0f, resourceScale[i], WHITE);
            if (value > 1)
            {
                drawTextWithBorder(std::to_string(value).c_str(), textPos[i], textSize, WHITE, BLACK, font);
            }
        }
    }

    if (gameState->isMining)
    {
        DrawTextureEx(images[PICKAXE], (Vector2){925, 980}, 0.0f, 4.0f, WHITE);
    }
    else
    {
        DrawTextureEx(images[SWORD], (Vector2){925, 980}, 0.0f, 4.0f, WHITE);
    }
}

/**
 * @brief Draws the logs at the bottom of the screen.
 *
 * Displays the logs in a scrollable area at the bottom of the screen.
 *
 * @param logs The vector of log messages to display.
 * @param font The font to use for drawing the text.
 */
void Renderer::drawLogs()
{
    if (!showLogs || renderedLogs.empty())
    {
        return;
    }

    int logHeight = 30;
    int spacing = 5;
    float fontSize = 20.0f;
    int padding = 20;

    // Find the maximum width needed for the logs
    float maxTextWidth = 0.0f;
    for (const std::string& log : renderedLogs)
    {
        float w = MeasureTextEx(font, log.c_str(), fontSize, 2).x;
        if (w > maxTextWidth)
        {
            maxTextWidth = w;
        }
    }
    int logWidth = (int)maxTextWidth + padding * 2;

    int totalHeight = (logHeight + spacing) * renderedLogs.size() - spacing;
    float rectX = 20; // Left margin
    float rectY = windowHeight - totalHeight - 200; // Bottom margin

    DrawRectangleRec({ rectX, rectY, (float)logWidth, (float)totalHeight }, Fade(GRAY, 0.5f));

    // Draw each log line inside the rectangle, text in white, no border
    for (size_t i = 0; i < renderedLogs.size(); ++i)
    {
        const std::string& log = renderedLogs[i];
        Vector2 position = { rectX + padding, rectY + (float)(logHeight + spacing) * i + 5 };
        DrawTextEx(font, log.c_str(), position, fontSize, 2, WHITE);
    }
}

/**
 * @brief Draws the pause menu.
 *
 * Displays the pause menu with options to continue, open options, or exit the game.
 * If options are open, it allows music selection and volume control.
 */
void Renderer::drawPauseMenu()
{
    if (!menuOpen)
    {
        return;
    }

    Rectangle menuRect = { (float)(windowWidth/2 - 200), (float)(windowHeight/2 - 200), 400.0f, 400.0f };
    DrawRectangleRec(menuRect, LIGHTGRAY);

    int borderThickness = 2;
    Color borderColor = DARKGRAY;
    DrawRectangleLinesEx(menuRect, borderThickness, borderColor);

    float btnY = menuRect.y + 120;

    if (!optionsOpen)
    {
        DrawText("Menu", menuRect.x + 160, menuRect.y + 40, 32, DARKGRAY);

        // Main pause menu
        if (GuiButton({menuRect.x + 100, btnY, 200, 40}, tr("continue").c_str()))
            menuOpen = false;
        btnY += 60;
        if (GuiButton({menuRect.x + 100, btnY, 200, 40}, "Options"))
            optionsOpen = true;
        btnY += 60;
        if (GuiButton({menuRect.x + 100, btnY, 200, 40}, tr("exit").c_str()))
            running = false;
    }
    else
    {
        if (musicMenuOpen)
        {
            DrawText("Jukebox", menuRect.x + 140, menuRect.y + 40, 32, DARKGRAY);

            // Music selection with arrows
            const char* musicNames[] = { "Cat", "Far", "Stal" };
            const int musicCount = 3;

            // Positioning
            int arrowWidth = 40;
            int labelWidth = 120;
            int spacing = 10;
            int labelX = menuRect.x + 100 + arrowWidth + spacing;
            int labelY = btnY - 5;
            Rectangle leftArrow = { menuRect.x + 100, (float)labelY, (float)arrowWidth, 40 };
            Rectangle labelRect = { (float)labelX, (float)labelY, (float)labelWidth, 40 };
            Rectangle rightArrow = { (float)(labelX + labelWidth - spacing), (float)labelY, (float)arrowWidth, 40.0f };
            // Left arrow
            if (GuiButton(leftArrow, "<"))
            {
                if (selectedMusicIndex == 1)
                    selectedMusicIndex = 3;
                else if (selectedMusicIndex == 2)
                    selectedMusicIndex = 1;
                else if (selectedMusicIndex == 3)
                    selectedMusicIndex = 2;
                setMusic(static_cast<MusicEnum>(selectedMusicIndex));
            }
            // Right arrow
            if (GuiButton(rightArrow, ">"))
            {
                if (selectedMusicIndex == 1)
                    selectedMusicIndex = 2;
                else if (selectedMusicIndex == 2)
                    selectedMusicIndex = 3;
                else if (selectedMusicIndex == 3)
                    selectedMusicIndex = 1;
                setMusic(static_cast<MusicEnum>(selectedMusicIndex));
            }

            // Draw label
            float fontSize = 24.0f;
            Vector2 textSize = MeasureTextEx(font, musicNames[selectedMusicIndex - 1], fontSize, 2);
            float textX = labelRect.x + (labelRect.width - textSize.x) / 2.0f;
            float textY = labelRect.y + (labelRect.height - textSize.y) / 2.0f;
            DrawTextEx(font, musicNames[selectedMusicIndex - 1], {textX - 10, textY}, fontSize, 2, DARKGRAY);
            // Mute switch
            labelY += 60;
            static bool prevMusicMuted = false;
            GuiToggle({menuRect.x + 100, float(labelY), 200, 40}, tr("mute").c_str(), &musicMuted);

            // Only act when mute state changes
            if (musicMuted != prevMusicMuted)
            {
                if (musicMuted)
                {
                    setMusic(SILENT);
                }
                else
                {
                    setMusic(static_cast<MusicEnum>(selectedMusicIndex));
                }
                prevMusicMuted = musicMuted;
            }

            // Volume slider
            labelY += 60;
            DrawText("Volume", menuRect.x + 100, labelY, 20, DARKGRAY);
            labelY += 30;
            GuiSliderBar(
                {menuRect.x + 100, float(labelY), 200, 20},
                "0", "100", &musicVolume, 0.0f, 1.0f
            );
            SetMusicVolume(musics[currentMusic], musicVolume);

            // Back button
            labelY += 50;
            if (GuiButton({menuRect.x + 100, float(labelY), 200, 40}, tr("back").c_str()))
            {
                musicMenuOpen = false;
            }
        }
        else
        {
            DrawText("Options", menuRect.x + 140, menuRect.y + 40, 32, DARKGRAY);

            btnY = menuRect.y + 120;
            if (GuiButton({menuRect.x + 100, btnY, 200, 40}, "Jukebox"))
                musicMenuOpen = true;
            btnY += 60;
            const char* languageNames[] = { "English", "Francais" };
            const int languageCount = 2;
            // Positioning
            int arrowWidth = 40;
            int labelWidth = 120;
            int spacing = 10;
            int labelX = menuRect.x + 100 + arrowWidth;
            int labelY = btnY;
            Rectangle leftArrow = { (float)(menuRect.x + 100), (float)labelY, (float)arrowWidth, 40 };
            Rectangle labelRect = { (float)labelX, (float)labelY, (float)labelWidth, 40 };
            Rectangle rightArrow = { (float)(labelX + labelWidth), (float)labelY, (float)arrowWidth, 40 };

            // Left arrow
            if (GuiButton(leftArrow, "<"))
            {
                selectedLanguageIndex = (selectedLanguageIndex - 1 + languageCount) % languageCount;
                currentLanguage = static_cast<Language>(selectedLanguageIndex);
            }
            // Right arrow
            if (GuiButton(rightArrow, ">"))
            {
                selectedLanguageIndex = (selectedLanguageIndex + 1) % languageCount;
                currentLanguage = static_cast<Language>(selectedLanguageIndex);
            }

            // Center the language name in the labelRect
            float fontSize = 14.0f;
            Vector2 textSize = MeasureTextEx(font, languageNames[selectedLanguageIndex], fontSize, 2);
            float textX = labelRect.x + (labelRect.width - textSize.x) / 2.0f;
            float textY = labelRect.y + (labelRect.height - textSize.y) / 2.0f;
            DrawTextEx(font, languageNames[selectedLanguageIndex], {textX, textY}, fontSize, 2, DARKGRAY);
            btnY += 60;
            if (GuiButton({menuRect.x + 100, btnY, 200, 40}, tr("back").c_str()))
            {
                optionsOpen = false;
            }
        }
    }
}

/**
 * @brief Handles tile selection based on mouse input.
 *
 * Checks if the mouse ray intersects with any tile's bounding box.
 * If it does, sets the selected tile and enables tile selection mode.
 * If no tile is selected, resets the selected tile and disables tile selection mode.
 */
void Renderer::handleTileSelection()
{
    Vector2 mousePos = GetMousePosition();
    Ray ray = GetMouseRay(mousePos, camera);

    for (Tile& tile : gameState->tiles)
    {
        if (RayIntersectsBox(ray, tile.getBoundingBox()))
        {
            selectedTile = Vector2{(float)tile.getX(), (float)tile.getY()};
            return;
        }
    }

    selectedTile = Vector2{-1, -1};
    tileSelection = false;
}

/**
 * @brief Draws the selected tile in the Renderer.
 *
 * If a tile is selected, it draws a transparent red cube around the tile's bounding box.
 * It also draws the bounding box in red for visibility.
 */
void Renderer::drawSelectedTile()
{
    if (selectedTile.x < 0 || selectedTile.y < 0)
    {
        return;
    }

    for (Tile& tile : gameState->tiles)
    {
        if (tile.getX() == static_cast<int>(selectedTile.x) && tile.getY() == static_cast<int>(selectedTile.y))
        {
            BoundingBox box = tile.getBoundingBox();
            Vector3 min = box.min;
            Vector3 max = box.max;

            Vector3 center = {
                (min.x + max.x) / 2.0f,
                (min.y + max.y) / 2.0f,
                (min.z + max.z) / 2.0f
            };
            Vector3 size = {
                (max.x - min.x),
                (max.y - min.y),
                (max.z - min.z)
            };

            Color transparentRed = {255, 0, 0, 60};
            DrawCubeV(center, size, transparentRed);
            DrawBoundingBox(box, RED);

            break;
        }
    }
}

void Renderer::drawTileInventory()
{
    if (!tileSelection || selectedTile.x < 0 || selectedTile.y < 0)
    {
        return;
    }

    // Find the selected tile
    const Tile* tile = nullptr;
    for (const Tile& t : gameState->tiles)
    {
        if (t.getX() == static_cast<int>(selectedTile.x) && t.getY() == static_cast<int>(selectedTile.y))
        {
            tile = &t;
            break;
        }
    }
    if (!tile)
    {
        return;
    }

    int width = images[TILE].width;
    int height = images[TILE].height;
    float scale = 3.0f;
    int scaledWidth = width * scale;
    int scaledHeight = height * scale;
    int posX = (windowWidth - scaledWidth) / 2;
    int posY = (windowHeight - scaledHeight) / 2;
    DrawTextureEx(images[TILE], (Vector2){(float)posX, (float)posY}, 0.0f, scale, WHITE);

    // Count the number of player on the tile
    int playerCount = 0;
    for (const Player& player : gameState->players)
    {
        if (player.getX() == static_cast<int>(selectedTile.x) && player.getY() == static_cast<int>(selectedTile.y))
        {
            playerCount++;
        }
    }

    int x = static_cast<int>(selectedTile.x);
    int y = static_cast<int>(selectedTile.y);
    std::string labelTile = "Tile (" + std::to_string(x) + ", " + std::to_string(y) + ")";
    std::string labelPlayers = "Player(s): " + std::to_string(playerCount);


    Vector2 labelPos = { 715, 432 };
    Vector2 labelPlayersPos = { 715 + 270, 432 };
    float fontSize = 32.0f;
    DrawTextEx(font, labelTile.c_str(), labelPos, fontSize, 2, BLACK);
    DrawTextEx(font, labelPlayers.c_str(), labelPlayersPos, fontSize, 2, BLACK);

    const int* inv = tile->getInventory();
    const int invSize = 7;

    const int resourceImages[7] = {PORK, COAL_ICON, IRON_ICON, REDSTONE_ICON, LAPIS_ICON, EMERALD_ICON, DIAMOND_ICON};
    const Vector2 resourcePos[7] = {
        {715, 471},   // PORK
        {769, 471},   // COAL
        {828, 473},   // IRON
        {877, 471},   // REDSTONE
        {931, 471},   // LAPIS
        {985, 471},   // EMERALD
        {1039, 471}   // DIAMOND
    };

    const float resourceScale[7] = {1.6f, 1.6f, 1.6f * 3.6f / 2.0f, 1.6f, 1.6f, 1.6f, 1.6f};
    const Vector2 textPos[7] = {
        {750, 495},   // PORK
        {804, 495},   // COAL
        {858, 495},   // IRON
        {912, 495},   // REDSTONE
        {966, 495},   // LAPIS
        {1020, 495},  // EMERALD
        {1074, 495}   // DIAMOND
    };

    const float textSize = 25.0f;

    for (int i = 0; i < invSize; ++i)
    {
        if (inv[i] > 0)
        {
            DrawTextureEx(images[resourceImages[i]], resourcePos[i], 0.0f, resourceScale[i], WHITE);
            if (inv[i] > 1)
            {
                drawTextWithBorder(std::to_string(inv[i]).c_str(), textPos[i], textSize, WHITE, BLACK, font);
            }
        }
    }
}

void Renderer::drawCrosshair()
{
    int width = images[CROSSHAIR].width;
    int height = images[CROSSHAIR].height;
    float scale = 3.0f;
    int scaledWidth = width * scale;
    int scaledHeight = height * scale;

    if (cameraMode == ORBITAL || cameraMode == LOCKED || IN_MENU)
    {
        Vector2 mousePos = GetMousePosition();
        int posX = mousePos.x - scaledWidth / 2;
        int posY = mousePos.y - scaledHeight / 2;
        DrawTextureEx(images[CROSSHAIR], (Vector2){(float)posX, (float)posY}, 0.0f, scale, WHITE);
        return;
    }

    if (cameraMode == FREE)
    {
        int posX = (windowWidth - scaledWidth) / 2;
        int posY = (windowHeight - scaledHeight) / 2;
        DrawTextureEx(images[CROSSHAIR], (Vector2){(float)posX, (float)posY}, 0.0f, scale, WHITE);
    }
}

/**
 * @brief Draws the players list in the Renderer.
 *
 * Currently, this function is a placeholder and does not implement any functionality.
 */
void Renderer::drawPlayersList()
{
    if (!showPlayersList)
    {
        return;
    }

    std::vector<const Player*> players;
    for (const Player& player : gameState->players)
    {
        players.push_back(&player);
    }

    int playersPerColumn = 15;
    int totalPlayers = players.size();
    int columns = (totalPlayers + playersPerColumn - 1) / playersPerColumn;

    int boxWidth = 400;
    int boxHeight = 40 + std::min(playersPerColumn, totalPlayers) * 41;
    int totalWidth = columns * boxWidth + (columns - 1) * 20; // 20px spacing between columns
    int boxY = (windowHeight - boxHeight) / 2;
    int startX = (windowWidth - totalWidth) / 2;

    float fontSize = 28.0f;

    for (int col = 0; col < columns; ++col)
    {
        int boxX = startX + col * (boxWidth + 20);
        int startIdx = col * playersPerColumn;
        int endIdx = std::min(startIdx + playersPerColumn, totalPlayers);

        DrawRectangle(boxX, boxY, boxWidth, boxHeight, Fade(GRAY, 0.85f));
        DrawRectangleLines(boxX, boxY, boxWidth, boxHeight, DARKGRAY);

        Vector2 titleSize = MeasureTextEx(font, "Players", fontSize, 2);
        DrawTextEx(font, "Players", {boxX + (boxWidth - titleSize.x) / 2, (float)boxY + 8}, fontSize, 2, BLACK);

        int y = boxY + 40;
        for (int i = startIdx; i < endIdx; ++i)
        {
            const Player* p = players[i];
            const int* inv = p->getInventory();
            const int invSize = 7;
            std::string invStr;
            for (int j = 0; j < invSize; ++j) {
                invStr += std::to_string(inv[j]);
                if (j + 1 < invSize) invStr += ",";
            }

            std::string line1 = "ID:" + std::to_string(p->getId()) +
                                " | Team:" + p->getTeam() +
                                " | Lvl:" + std::to_string(p->getLevel());
            std::string line2 = "Inv:[" + invStr + "]";

            float lineFontSize = 18.0f;
            DrawTextEx(font, line1.c_str(), {(float)boxX + 20, (float)y}, lineFontSize, 2, BLACK);
            y += 20;
            DrawTextEx(font, line2.c_str(), {(float)boxX + 20, (float)y}, lineFontSize, 2, DARKGRAY);
            y += 20;
        }
    }
}

void Renderer::spawnAnimation(float x, float y, const std::vector<Texture2D>& frames)
{
    float tileSize = 0.4f;
    float tileSpan = 5 * tileSize + 0.05f;
    float centerX = (x * tileSpan + (5 * tileSize) / 2.0f) - 0.5f;
    float centerZ = (y * tileSpan + (5 * tileSize) / 2.0f) - 0.5f;
    activeAnimations.push_back(AnimationInstance{
        &frames, 0.08f, 0.0f, 0, (int)frames.size(), false, Vector2{centerX, centerZ}
    });
}

/**
 * @brief Draws the players list in the Renderer.
 *
 * Draw the animations waiting in queue
 */
void Renderer::drawAnimations()
{
    while (!gameState->incantationAnimationsStart.empty()) {
        auto [x, y] = gameState->incantationAnimationsStart.front();
        gameState->incantationAnimationsStart.pop();
        spawnAnimation(x, y, gustFrames);
    }
    while (!gameState->incantationAnimationsEnd.empty()) {
        auto [x, y] = gameState->incantationAnimationsEnd.front();
        gameState->incantationAnimationsEnd.pop();
        spawnAnimation(x, y, explosionFrames);
    }
    while (!gameState->broadcastAnimation.empty()) {
        auto [x, y] = gameState->broadcastAnimation.front();
        gameState->broadcastAnimation.pop();
        spawnAnimation(x, y, sweepFrames);
    }

    for (auto it = activeAnimations.begin(); it != activeAnimations.end(); ) {
        AnimationInstance& anim = *it;
        if (!anim.finished) {
            anim.timer += GetFrameTime();
            if (anim.timer >= anim.frameTime) {
                anim.timer = 0.0f;
                anim.currentFrame++;
                if (anim.currentFrame >= anim.frameCount) {
                    anim.currentFrame = anim.frameCount - 1;
                    anim.finished = true;
                }
            }
        }
        if (!anim.frames->empty())
            DrawBillboard(camera, (*anim.frames)[anim.currentFrame], {anim.position.x, 0.5f, anim.position.y}, 2.0f, WHITE);

        if (anim.finished)
            it = activeAnimations.erase(it);
        else
            ++it;
    }
}

/**
 * @brief Draws the winner team in the Renderer.
 *
 * Draw the winner team
 */
void Renderer::drawWinner()
{
    if (gameState->teamWinner.empty())
    {
        return;
    }

    int victoryWidth = images[VICTORY].width;
    int victoryHeight = images[VICTORY].height;
    int margin = 20;
    int posX = windowWidth - victoryWidth - margin;
    int posY = margin;
    DrawTexture(images[VICTORY], posX, posY, WHITE);
    std::string winnerText = gameState->teamWinner + " wins!";
    Vector2 textSize = MeasureTextEx(font, winnerText.c_str(), 18, 2);
    float textX = posX + (victoryWidth - textSize.x) / 2.0f - 53;
    float textY = posY + victoryHeight - 30;
    DrawTextEx(font, winnerText.c_str(), {textX, textY}, 18, 2, WHITE);
}

/**
 * @brief Draws the eggs in the Renderer.
 *
 * Iterates through the list of eggs and draws them as billboards at their respective positions.
 */
void Renderer::drawEggs()
{
    if (!gameState->showEggs || gameState->eggs.empty())
    {
        return;
    }

    for (const Egg& egg : gameState->eggs)
    {
        egg.display(models[FLOWER]);
    }
}
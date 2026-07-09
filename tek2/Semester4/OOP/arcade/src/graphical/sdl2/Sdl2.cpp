/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Sdl2.cpp
*/

#include "Sdl2.hpp"

static std::unique_ptr<Sdl2> graphical;

void __attribute__((destructor)) cleanup()
{
    graphical.reset();
    SDL_Quit();
}

extern "C"
{
    const char *GraphicName()
    {
        return "Sdl2";
    }

    IGraphical *getInstance()
    {
        if (!graphical)
        {
            graphical = std::make_unique<Sdl2>();
        }
        return graphical.release();
    }
}

Sdl2::Sdl2()
{
    _window = SDL_CreateWindow("SDL2 Window", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);
    if (!_window)
    {
        std::cerr << "Error initializing SDL2 window: " << SDL_GetError() << std::endl;
        exit(84);
    }
    _renderer = SDL_CreateRenderer(_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!_renderer)
    {
        std::cerr << "Error creating SDL2 renderer: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(_window);
        exit(84);
    }
    if (TTF_Init() < 0)
    {
        std::cerr << "Error initializing SDL_ttf: " << TTF_GetError() << std::endl;
        exit(84);
    }

    _font = TTF_OpenFont("assets/fonts/contrax.otf", 12);
    if (!_font)
    {
        std::cerr << "Error loading font: " << TTF_GetError() << std::endl;
        exit(84);
    }

    SDL_SetRenderDrawColor(_renderer, 0, 0, 0, 255);
    SDL_RenderClear(_renderer);

    _mapBox = {0, 0, 800, 600};
    _titleBox = {604, 20, 176, 120};
    _scoreBox = {604, 160, 176, 420};
    _overBox = {160, 230, 300, 100};

    _texture = SDL_CreateTexture(_renderer, SDL_PIXELFORMAT_RGBA8888, SDL_TEXTUREACCESS_TARGET, 800, 600);
    if (!_texture)
    {
        std::cerr << "Error creating texture: " << SDL_GetError() << std::endl;
    }
}

Sdl2::~Sdl2()
{
    if (_texture)
    {
        SDL_DestroyTexture(_texture);
    }
    if (_renderer)
    {
        SDL_DestroyRenderer(_renderer);
    }
    if (_window)
    {
        SDL_DestroyWindow(_window);
    }
    if (_font)
    {
        TTF_CloseFont(_font);
    }
    TTF_Quit();
}

void Sdl2::render()
{
    SDL_SetRenderTarget(_renderer, nullptr);
    SDL_RenderCopy(_renderer, _texture, nullptr, &_mapBox);
    SDL_RenderPresent(_renderer);
}

void Sdl2::renderText(const std::string &text, TTF_Font *font, SDL_Color color, int x, int y)
{
    SDL_Surface* surface = TTF_RenderText_Solid(font, text.c_str(), color);
    SDL_Texture* texture = SDL_CreateTextureFromSurface(_renderer, surface);

    SDL_Rect dst = {x, y, surface->w, surface->h};
    SDL_RenderCopy(_renderer, texture, nullptr, &dst);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}

void Sdl2::clear()
{
    SDL_SetRenderDrawColor(_renderer, 0, 0, 0, 255);
    SDL_RenderClear(_renderer);
    SDL_SetRenderTarget(_renderer, _texture);
    SDL_RenderClear(_renderer);
    SDL_SetRenderTarget(_renderer, nullptr);
}


SDL_Color getColor(int colorCode)
{
    switch (colorCode)
    {
        case 0: return {255, 255, 255, 255};
        case 1: return {255, 0, 0, 255};
        case 2: return {0, 255, 0, 255};
        case 3: return {0, 0, 255, 255};
        case 4: return {144, 238, 144, 255};
        case 5: return {0, 255, 255, 255};
        case 6: return {0, 0, 0, 255};
        default: return {255, 255, 255, 255};
    }
}

void Sdl2::drawMap(const std::vector<std::vector<MapCell>> &cellMap)
{
    SDL_SetRenderTarget(_renderer, _texture);

    SDL_SetRenderDrawColor(_renderer, 0, 0, 255, 255);
    SDL_RenderFillRect(_renderer, &_mapBox);
    SDL_SetRenderDrawColor(_renderer, 0, 0, 0, 255);
    SDL_RenderFillRect(_renderer, &_titleBox);
    SDL_RenderFillRect(_renderer, &_scoreBox);

    for (size_t y = 0; y < cellMap.size(); y++)
    {
        for (size_t x = 0; x < cellMap[y].size(); x++)
        {
            SDL_Color color = getColor(static_cast<int>(cellMap[y][x]._color));
            SDL_SetRenderDrawColor(_renderer, color.r, color.g, color.b, color.a);
            SDL_Rect cell = {
                static_cast<int>(x * 14 + 20),
                static_cast<int>(y * 14 + 20),
                14, 14
            };
            SDL_RenderFillRect(_renderer, &cell);
        }
    }
    SDL_SetRenderTarget(_renderer, nullptr);
}

void Sdl2::drawGameOver(const std::vector<std::vector<MapCell>> &cellMap, const std::string &score)
{
    drawMap(cellMap);

    SDL_SetRenderTarget(_renderer, _texture);

    // Draw the black background box
    SDL_SetRenderDrawColor(_renderer, 0, 0, 0, 255);
    SDL_RenderFillRect(_renderer, &_overBox);

    // Set up lines of text
    std::vector<std::string> lines = {
        "                GAME OVER",
        "PRESS SPACE TO RESTART",
        "                SCORE: " + score
    };

    int y = _overBox.y + 10;
    for (const std::string &line : lines)
    {
        renderText(line, _font, _white, 200, y);
        y += 30;
    }

    SDL_SetRenderTarget(_renderer, nullptr);
}

void Sdl2::drawTitle(const std::string &title)
{
    SDL_SetRenderTarget(_renderer, _texture);

    renderText(title.c_str(), _font, _white, 620, 50);

    SDL_SetRenderTarget(_renderer, nullptr);
}

void Sdl2::drawScore(const std::string &score)
{
    SDL_SetRenderTarget(_renderer, _texture);

    std::string scoreText = "SCORE: " + score;
    renderText(scoreText, _font, _white, 620, 90);

    SDL_SetRenderTarget(_renderer, nullptr);
}

void Sdl2::drawBestScore(const std::vector<std::string> &bestScores)
{
    SDL_SetRenderTarget(_renderer, _texture);

    // Title
    renderText("BEST SCORES:", _font, _white, 620, 180);

    // Scores
    int startY = 220;
    int lineHeight = 20;

    for (size_t i = 0; i < bestScores.size(); ++i)
    {
        renderText(bestScores[i].c_str(), _font, _white, 620, startY + static_cast<int>(i * lineHeight));
    }

    SDL_SetRenderTarget(_renderer, nullptr);
}

void Sdl2::drawGrid(int width, int height)
{
    for (int y = 1; y < height - 1; y++)
    {
        for (int x = 2; x < width - 2; x++)
        {
            SDL_Rect cell = {x, y, 1, 1};

            if ((x == (((width / 4.f) * 3) - 20) || x == (((width / 4.f) * 3) - 19)
            || y == 1 || y == 2 || y == 149 || y == 150 || y == ((height / 4) * 3) || y == ((height / 4) * 3 + 1))
            && (y >= 1) && (y <= (height / 4) * 3 + 1))
            {
                SDL_SetRenderDrawColor(_renderer, 255, 255, 255, 255);
            }
            else
            {
                SDL_SetRenderDrawColor(_renderer, 50, 50, 50, 255);
            }
            SDL_RenderFillRect(_renderer, &cell);
        }
    }

    TTF_Font *font = TTF_OpenFont("assets/fonts/contrax.otf", 50);
    renderText("ARCADE", font, _gold, (width - 6) / 5, 110 / 3);
    TTF_CloseFont(font);

    font = TTF_OpenFont("assets/fonts/contrax.otf", 20);
    renderText("GAMES", font, _gold, (width - 7) / 7, 185);
    renderText("GRAPHICS", font, _gold, (width - 100) / 2, 185);
    TTF_CloseFont(font);
}

void Sdl2::drawGameOrGraphics(
    int what, const std::vector<std::string> &items, int selected, int hover, int winWidth)
{
    int yOffset = 250;
    float spacing = 40.0f;

    for (size_t i = 0; i < items.size(); i++)
    {
        SDL_Color color = _white;
        if (static_cast<int>(i) == hover)
        {
            color = {0, 255, 255, 255};
        }
        else if (static_cast<int>(i) == selected)
        {
            color = {0, 255, 0, 255};
        }

        int xOffset = (what == 1) ? (winWidth / 6.5f) : (winWidth / 1.5f) - 40;
        renderText(items[i].c_str(), _font, color, xOffset, (yOffset + spacing * i));
    }
}

void Sdl2::drawGameBindings(int winHeight)
{
    int yOffset = ((winHeight / 4) * 3) + 15;
    int xOffset = 15;
    int spacing = 20;

    std::vector<std::string> texts =
    {
        "LEFT/RIGHT: change selection table",
        "UP/DOWN:    change position on the table",
        "SELECT:        select the lib on your position",
        "ENTER:          launch the selected game with the selected graphic",
        "TAB:               switch graphic lib",
        "SHIFT TAB:   switch game lib"
    };

    for (size_t i = 0; i < texts.size(); ++i)
    {
        renderText(texts[i].c_str(), _font, _gold, xOffset, (yOffset + spacing * i));
    }
}

void Sdl2::drawPlayerName(const std::string &name, bool typing, int winWidth)
{
    TTF_Font *font = TTF_OpenFont("assets/fonts/contrax.otf", 15);
    renderText("Player name:", font, _white, (winWidth - 12) - 160, 45);
    TTF_CloseFont(font);

    if (!name.empty())
    {
        SDL_Color textColor = typing ? SDL_Color{255, 255, 0, 255} : SDL_Color{255, 255, 255, 255};
        renderText(name, _font, textColor, (winWidth - static_cast<int>(name.length())) - 165, 80);
    }
}

void Sdl2::drawMenu(
    const std::vector<std::string> games, const std::vector<std::string> graphics,
    int selectedGame, int selectedGraphic, int hoverGame, int hoverGraphic,
    std::string playerName)
{
    SDL_SetRenderTarget(_renderer, _texture);

    int winWidth, winHeight;
    SDL_GetWindowSize(_window, &winWidth, &winHeight);

    drawGrid(winWidth, winHeight);
    drawGameBindings(winHeight);
    drawGameOrGraphics(1, games, selectedGame, hoverGame, winWidth);
    drawGameOrGraphics(2, graphics, selectedGraphic, hoverGraphic, winHeight);

    if (hoverGame == -1 && hoverGraphic == -1)
    {
        drawPlayerName(playerName, true, winWidth);
    }
    else
    {
        drawPlayerName(playerName, false, winWidth);
    }

    SDL_SetRenderTarget(_renderer, nullptr);
}

void getKeyTyping(std::vector<Event> &events, SDL_Keycode key)
{
    if (key >= SDLK_a && key <= SDLK_z)
    {
        char character = static_cast<char>('a' + (key - SDLK_a));
        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::TYPING, character));
    }
    else if (key == SDLK_BACKSPACE)
    {
        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::TYPING, '$'));
    }
}

std::vector<Event> Sdl2::getEvents()
{
    std::vector<Event> events;
    SDL_Event sdlEvent;

    while (SDL_PollEvent(&sdlEvent))
    {
        switch (sdlEvent.type)
        {
            case SDL_QUIT:
                events.push_back(Event(EventType::QUIT));
                break;
            case SDL_KEYDOWN:
                switch (sdlEvent.key.keysym.sym)
                {
                    case SDLK_UP:
                        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::UP_ARROW));
                        break;
                    case SDLK_DOWN:
                        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::DOWN_ARROW));
                        break;
                    case SDLK_LEFT:
                        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::LEFT_ARROW));
                        break;
                    case SDLK_RIGHT:
                        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::RIGHT_ARROW));
                        break;
                    case SDLK_SPACE:
                        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::SPACE));
                        break;
                    case SDLK_RETURN:
                    case SDLK_KP_ENTER:
                        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::ENTER));
                        break;
                    case SDLK_COMMA:
                        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::COMMA));
                        break;
                    case SDLK_TAB:
                        if (sdlEvent.key.keysym.mod & KMOD_SHIFT)
                        {
                            events.push_back(Event(EventType::SWITCH_GAMES));
                        }
                        else
                        {
                            events.push_back(Event(EventType::SWITCH_GRAPHICS));
                        }
                        break;
                    case SDLK_ESCAPE:
                        events.push_back(Event(EventType::QUIT));
                        break;
                    default:
                        getKeyTyping(events, sdlEvent.key.keysym.sym);
                        break;
                }
                break;
            default:
                break;
        }
    }
    return events;
}

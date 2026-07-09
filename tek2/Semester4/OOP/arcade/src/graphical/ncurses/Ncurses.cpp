/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Ncurses
*/

#include "Ncurses.hpp"

#define KEY_ESCAPE 27
#define KEY_TAB 9
#define KEY_SPACE ' '
#define KEY_ENTERv2 10
#define KEY_DEL 263
#define KEY_COMMA ','

static std::unique_ptr<Ncurses> graphical;

void __attribute__((constructor)) init()
{
}

void __attribute__((destructor)) cleanup()
{
    graphical.reset();
}

extern "C"
{
    const char *GraphicName()
    {
        return "Ncurses";
    }

    IGraphical *getInstance()
    {
        if (!graphical)
        {
            graphical = std::make_unique<Ncurses>();
        }
        return graphical.release();
    }
}

Ncurses::Ncurses()
{
    _window = initscr();
    if (_window == nullptr)
    {
        throw std::runtime_error("Error initializing ncurses");
    }
    noecho();
    curs_set(0);
    keypad(_window, TRUE);
    nodelay(_window, TRUE);
    timeout(0);
    start_color();
    _gameBox = newwin(42, 84, 3, 4);
    _nameAndScoreBox = newwin(9, 42, 3, 90);
    _bestScoreBox = newwin(34, 42, 11, 90);
    init_color(5, 144, 238, 144);
    init_pair(0, COLOR_WHITE, COLOR_WHITE);
    init_pair(1, COLOR_RED, COLOR_RED);
    init_pair(2, COLOR_GREEN, COLOR_GREEN);
    init_pair(3, COLOR_BLUE, COLOR_BLUE);
    init_pair(4, 5, 5);
    init_pair(5, COLOR_CYAN, COLOR_CYAN);
    init_pair(6, COLOR_BLACK, COLOR_BLACK);
    init_pair(7, COLOR_WHITE, COLOR_BLACK);
    init_pair(8, COLOR_BLACK, COLOR_WHITE);
    init_pair(9, COLOR_BLUE, COLOR_WHITE);
    init_pair(10, COLOR_BLACK, COLOR_BLUE);
    wbkgd(_gameBox, COLOR_PAIR(3));
    wbkgd(_nameAndScoreBox, COLOR_PAIR(3));
    wbkgd(_bestScoreBox, COLOR_PAIR(3));
}

Ncurses::~Ncurses()
{
    endwin();

    if (_gameBox)
    {
        delwin(_gameBox);
    }
    if (_nameAndScoreBox)
    {
        delwin(_nameAndScoreBox);
    }
    if (_bestScoreBox)
    {
        delwin(_bestScoreBox);
    }
}

void Ncurses::render()
{
    if (_window)
    {
        wrefresh(_window);
    }
    if (_gameBox)
    {
        wrefresh(_gameBox);
    }
    if (_nameAndScoreBox)
    {
        wrefresh(_nameAndScoreBox);
    }
    if (_bestScoreBox)
    {
        wrefresh(_bestScoreBox);
    }
}

void Ncurses::clear()
{
    if (_window)
    {
        wclear(_window);
    }
    if (_gameBox)
    {
        wclear(_gameBox);
    }
    if (_nameAndScoreBox)
    {
        wclear(_nameAndScoreBox);
    }
    if (_bestScoreBox)
    {
        wclear(_bestScoreBox);
    }
}

void Ncurses::drawMap(const std::vector<std::vector<MapCell>> &cellMap)
{
    for (size_t y = 0; y < cellMap.size(); ++y)
    {
        for (size_t x = 0; x < cellMap[y].size(); ++x)
        {
            wattron(_gameBox, COLOR_PAIR((int)cellMap[y][x]._color));
            mvwprintw(_gameBox, y + 1, (x * 2) + 2, "%c", cellMap[y][x]._c);
            mvwprintw(_gameBox, y + 1, (x * 2) + 3, "%c", cellMap[y][x]._c);
            wattroff(_gameBox, COLOR_PAIR((int)cellMap[y][x]._color));
        }
    }
}

void Ncurses::drawGameOver(const std::vector<std::vector<MapCell>> &cellMap, const std::string &score)
{
    drawMap(cellMap);

    int maxWidth = getmaxx(_gameBox);

    wattron(_gameBox, COLOR_PAIR(7));
    mvwprintw(_gameBox, 16, 30, "/======================\\");
    mvwprintw(_gameBox, 17, 30, "|       GAMEOVER       |");
    mvwprintw(_gameBox, 18, 30, "\\======================/");
    mvwprintw(_gameBox, 20, (maxWidth - 22) / 2, "PRESS SPACE TO RESTART");
    mvwprintw(_gameBox, 21, (maxWidth -score.size() - 7) / 2, "SCORE: %s", score.c_str());
    wattroff(_gameBox, COLOR_PAIR(7));
}

void Ncurses::drawTitle(const std::string &title)
{
    int maxHeight = getmaxy(_nameAndScoreBox);
    int maxWidth = getmaxx(_nameAndScoreBox);
    int xOffset = (maxWidth - title.size()) / 2;

    wattron(_nameAndScoreBox, COLOR_PAIR(7));
    for (int height = 1; height < maxHeight - 1; height++)
    {
        for (int width = 1; width < maxWidth - 3; width++)
        {
            mvwprintw(_nameAndScoreBox, height, width + 1, " ");
        }
    }
    mvwprintw(_nameAndScoreBox, 3, xOffset, "%s", title.c_str());
    wattroff(_nameAndScoreBox, COLOR_PAIR(7));
}

void Ncurses::drawScore(const std::string &score)
{
    int maxWidth = getmaxx(_nameAndScoreBox);
    int xOffset = (maxWidth - score.size() - 7) / 2;

    wattron(_nameAndScoreBox, COLOR_PAIR(7));
    mvwprintw(_nameAndScoreBox, 5, xOffset, "SCORE: %s", score.c_str());
    wattroff(_nameAndScoreBox, COLOR_PAIR(7));
}

void Ncurses::drawBestScore(const std::vector<std::string> &bestScores)
{
    int maxHeight = getmaxy(_bestScoreBox);
    int maxWidth = getmaxx(_bestScoreBox);

    wattron(_bestScoreBox, COLOR_PAIR(7));
    for (int height = 1; height < maxHeight - 1; height++)
    {
        for (int width = 1; width < maxWidth - 3; width++)
        {
            mvwprintw(_bestScoreBox, height, width + 1, " ");
        }
    }

    mvwprintw(_bestScoreBox, 3, (maxWidth - 12) / 2, "BEST SCORES:");

    int xOffset = 0;
    int height = 5;
    for (const std::string & score : bestScores)
    {
        xOffset = (maxWidth - score.size()) / 2;
        mvwprintw(_bestScoreBox, height, xOffset, "%s", score.c_str());
        height++;
    }
    wattroff(_bestScoreBox, COLOR_PAIR(7));
}

void drawGrid(WINDOW *_gameBox)
{
    int maxHeight = getmaxy(_gameBox);
    int maxWidth = getmaxx(_gameBox);
    int midMaxWidth = maxWidth / 2;

    for (int y = 1; y < maxHeight - 1; y++)
    {
        for (int x = 2; x < maxWidth - 2; x++)
        {
            if ((x == midMaxWidth || x == midMaxWidth + 1) && y >= 8 && y <= 32)
            {
                wattron(_gameBox, COLOR_PAIR(3));
                mvwprintw(_gameBox, y, x, " ");
                wattroff(_gameBox, COLOR_PAIR(3));
            }
            else if (y == 8 || y == 32)
            {
                mvwprintw(_gameBox, y, x, " ");
            }
            else
            {
                wattron(_gameBox, COLOR_PAIR(6));
                mvwprintw(_gameBox, y, x, " ");
                wattroff(_gameBox, COLOR_PAIR(6));
            }
        }
    }

    int yOffset = 12;
    int xOffset = (maxWidth - 5) / 4;

    wattron(_gameBox, COLOR_PAIR(7));

    mvwprintw(_gameBox, yOffset, xOffset, "GAMES");
    xOffset = (maxWidth - 8) / 1.30;
    mvwprintw(_gameBox, yOffset, xOffset, "GRAPHICS");
    xOffset = (maxWidth - 6) / 2;
    mvwprintw(_gameBox, yOffset / 3, xOffset, "ARCADE");

    wattroff(_gameBox, COLOR_PAIR(7));
}

void drawGameOrGraphics(WINDOW *_gameBox, int what,
    const std::vector<std::string> item, int selected, int hover)
{
    int xOffset = 0;
    int yOffset = 15;
    int maxWidth = getmaxx(_gameBox);

    for (size_t index = 0; index < item.size(); index++)
    {
        if (what == 1)
        {
            xOffset = (maxWidth - item[index].size()) / 4;
        }
        else
        {
            xOffset = (maxWidth - item[index].size()) / 1.30;
        }
        yOffset += 2;

        if (index == static_cast<std::size_t>(hover))
        {
            wattron(_gameBox, COLOR_PAIR(8));
            mvwprintw(_gameBox, yOffset, xOffset, "%s", item[index].c_str());
            wattroff(_gameBox, COLOR_PAIR(8));
        }
        else if (index == static_cast<std::size_t>(selected))
        {
            wattron(_gameBox, COLOR_PAIR(10));
            mvwprintw(_gameBox, yOffset, xOffset, "%s", item[index].c_str());
            wattroff(_gameBox, COLOR_PAIR(10));
        }
        else
        {
            wattron(_gameBox, COLOR_PAIR(7));
            mvwprintw(_gameBox, yOffset, xOffset, "%s", item[index].c_str());
            wattroff(_gameBox, COLOR_PAIR(7));
        }
    }
}

void drawGameBindings(WINDOW *_gameBox)
{
    int xOffset = 5;
    int yOffset = 34;

    wattron(_gameBox, COLOR_PAIR(7));
    mvwprintw(_gameBox, yOffset, xOffset,     "LEFT/RIGHT: change selection table");
    mvwprintw(_gameBox, yOffset + 1, xOffset, "UP/DOWN:    change position on the table");
    mvwprintw(_gameBox, yOffset + 2, xOffset, "SELECT:     select the lib on your position");
    mvwprintw(_gameBox, yOffset + 3, xOffset, "ENTER:      launch the selected game with the selected graphic");
    mvwprintw(_gameBox, yOffset + 4, xOffset, "TAB:        switch graphic lib");
    mvwprintw(_gameBox, yOffset + 5, xOffset, "SHIFT TAB:  switch game lib");
    wattroff(_gameBox, COLOR_PAIR(7));
}

void drawPlayerName(WINDOW *nameAndScoreBox, const std::string &playerName, bool typing)
{
    int maxHeight = getmaxy(nameAndScoreBox);
    int maxWidth = getmaxx(nameAndScoreBox);
    int xOffset = (maxWidth - playerName.size()) / 2;

    wattron(nameAndScoreBox, COLOR_PAIR(7));
    for (int height = 1; height < maxHeight - 1; height++)
    {
        for (int width = 1; width < maxWidth - 3; width++)
        {
            mvwprintw(nameAndScoreBox, height, width + 1, " ");
        }
    }

    mvwprintw(nameAndScoreBox, 3, (maxWidth - 12) / 2, "Player name:");
    wattroff(nameAndScoreBox, COLOR_PAIR(7));

    if (typing)
    {
        wattron(nameAndScoreBox, COLOR_PAIR(8));
        mvwprintw(nameAndScoreBox, 5, xOffset - 1, "[%s]", playerName.c_str());
        wattroff(nameAndScoreBox, COLOR_PAIR(8));
    }
    else
    {
        wattron(nameAndScoreBox, COLOR_PAIR(7));
        mvwprintw(nameAndScoreBox, 5, xOffset - 1, "[%s]", playerName.c_str());
        wattroff(nameAndScoreBox, COLOR_PAIR(7));
    }
}

void Ncurses::drawMenu(
    const std::vector<std::string> games, const std::vector<std::string> graphics,
    int selectedGame, int selectedGraphic, int hoverGame, int hoverGraphic,
    std::string playerName)
{
    drawGrid(_gameBox);

    drawGameOrGraphics(_gameBox, 1, games, selectedGame, hoverGame);
    drawGameOrGraphics(_gameBox, 2, graphics, selectedGraphic, hoverGraphic);

    drawGameBindings(_gameBox);

    if (hoverGame == -1 && hoverGraphic == -1)
    {
        drawPlayerName(_nameAndScoreBox, playerName, true);
    }
    else
    {
        drawPlayerName(_nameAndScoreBox, playerName, false);
    }
}

void getKeyTyping(std::vector<Event> &events, int key)
{
    if ((key >= 'A' && key <= 'Z') || (key >= 'a' && key <= 'z'))
    {
        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::TYPING, key));
    }
    else if (key == KEY_DEL)
    {
        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::TYPING, '$'));
    }
}

std::vector<Event> Ncurses::getEvents()
{
    std::vector<Event> events;
    int key = wgetch(_window);
    switch (key)
    {
        case ERR:
            break;
        case KEY_UP:
            events.push_back(Event(EventType::KEY_PRESSED, KeyCode::UP_ARROW));
            break;
        case KEY_DOWN:
            events.push_back(Event(EventType::KEY_PRESSED, KeyCode::DOWN_ARROW));
            break;
        case KEY_LEFT:
            events.push_back(Event(EventType::KEY_PRESSED, KeyCode::LEFT_ARROW));
            break;
        case KEY_RIGHT:
            events.push_back(Event(EventType::KEY_PRESSED, KeyCode::RIGHT_ARROW));
            break;
        case KEY_SPACE:
            events.push_back(Event(EventType::KEY_PRESSED, KeyCode::SPACE));
            break;
        case KEY_ENTERv2:
            events.push_back(Event(EventType::KEY_PRESSED, KeyCode::ENTER));
            break;
        case KEY_COMMA:
            events.push_back(Event(EventType::KEY_PRESSED, KeyCode::COMMA));
            break;
        case KEY_TAB:
            events.push_back(Event(EventType::SWITCH_GRAPHICS));
            break;
        case KEY_BTAB:
            events.push_back(Event(EventType::SWITCH_GAMES));
            break;
        case KEY_ESCAPE:
            events.push_back(Event(EventType::QUIT));
            break;
        default:
            getKeyTyping(events, key);
            break;
    }
    return events;
}

/*
** EPITECH PROJECT, 2024
** Arcade
** File description:
** Sfml.cpp
*/

#include <iostream>
#include <memory>
#include <vector>

#include "Sfml.hpp"

#define OFFSET 20

static std::unique_ptr<Sfml> graphical;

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
        return "Sfml";
    }

    IGraphical *getInstance()
    {
        if (!graphical)
        {
            graphical = std::make_unique<Sfml>();
        }
        return graphical.release();
    }
}

Sfml::Sfml()
{
    _window.create(sf::VideoMode(800, 600), "Arcade");
    if (!_window.isOpen())
    {
        std::cerr << "Error initializing SFML window" << std::endl;
        exit(84);
    }
    _window.setFramerateLimit(60);

    if (!_font.loadFromFile("assets/fonts/contrax.otf")) {
        std::cerr << "Error loading font" << std::endl;
        exit(84);
    }

    for (size_t y = 0; y < 40; ++y)
    {
        std::vector<sf::RectangleShape> row;
        for (size_t x = 0; x < 40; ++x)
        {
            sf::RectangleShape cell(sf::Vector2f(14, 14));
            cell.setPosition(x * 14 + OFFSET, y * 14 + OFFSET);
            cell.setFillColor(sf::Color::White);
            row.push_back(cell);
        }
        _map.push_back(row);
    }
    _mapBox = sf::RectangleShape(sf::Vector2f(600, 600));
    _mapBox.setPosition(0, 0);
    _mapBox.setFillColor(sf::Color::Blue);

    sf::RectangleShape scoreBox(sf::Vector2f(186, 600));
    scoreBox.setPosition(614, 0);
    scoreBox.setFillColor(sf::Color::Blue);
    _scoresBox.push_back(scoreBox);

    sf::RectangleShape title(sf::Vector2f(146, 120));
    title.setPosition(634, 20);
    title.setFillColor(sf::Color::Black);
    _scoresBox.push_back(title);

    sf::RectangleShape bestBox(sf::Vector2f(146, 420));
    bestBox.setPosition(634, 160);
    bestBox.setFillColor(sf::Color::Black);
    _scoresBox.push_back(bestBox);

    sf::RectangleShape GameOverBox(sf::Vector2f(300, 100));
    GameOverBox.setPosition(160, 230);
    GameOverBox.setFillColor(sf::Color::Black);
    _overBox = GameOverBox;

    _whiteText.setFont(_font);
    _whiteText.setFillColor(sf::Color::White);
    _whiteText.setCharacterSize(12);

    _yellowText.setFont(_font);
    _yellowText.setFillColor(sf::Color(255, 215, 0));
    _canRender = true;
}

Sfml::~Sfml()
{
    if (_window.isOpen())
    {
        _window.close();
    }
}

void Sfml::render()
{
    if (_canRender)
    {
        _window.display();
        _canRender = false;
    }
}

void Sfml::clear()
{
    _window.clear();
    _canRender = true;
}

sf::Color getColor(int colorCode)
{
    switch (colorCode)
    {
        case 0: return sf::Color::White;
        case 1: return sf::Color::Red;
        case 2: return sf::Color::Green;
        case 3: return sf::Color::Blue;
        case 4: return sf::Color(144, 238, 144);
        case 5: return sf::Color::Cyan;
        case 6: return sf::Color::Black;
        default: return sf::Color::White;
    }
}

void Sfml::drawMap(const std::vector<std::vector<MapCell>> &cellMap)
{
    _window.draw(_mapBox);
    for (size_t n = 0; n < 3; n++)
    {
        _window.draw(_scoresBox[n]);
    }

    for (size_t y = 0; y < 40; ++y)
    {
        for (size_t x = 0; x < 40; ++x)
        {
            _map[y][x].setFillColor(getColor((int)cellMap[y][x]._color));
            _window.draw(_map[y][x]);
        }
    }
}

void Sfml::drawGameOver(const std::vector<std::vector<MapCell>> &cellMap, const std::string &score)
{
    drawMap(cellMap);

    _window.draw(_overBox);
    _whiteText.setString("\t\t\t\tGAMEOVER\n\nPRESS SPACE TO RESTART\n\t\t\t\tSCORE: " + score);
    _whiteText.setPosition(200, 250);
    _window.draw(_whiteText);
}

void Sfml::drawTitle(const std::string &title)
{
    _whiteText.setString(title);
    _whiteText.setPosition(650, 50);
    _window.draw(_whiteText);
}

void Sfml::drawScore(const std::string &score)
{
    _whiteText.setString("SCORE: " + score);
    _whiteText.setPosition(650, 100);
    _window.draw(_whiteText);
}

void Sfml::drawBestScore(const std::vector<std::string> &bestScores)
{
    float labelX = 640.f;
    float labelY = 185.f;

    _whiteText.setString("BEST SCORES:");
    _whiteText.setPosition(labelX, labelY);
    _window.draw(_whiteText);

    float startX = labelX;
    float startY = labelY + 40.f;
    float lineSpacing = 20.f;

    for (size_t i = 0; i < bestScores.size(); ++i)
    {
        _whiteText.setString(bestScores[i]);
        _whiteText.setPosition(startX, startY + i * lineSpacing);
        _window.draw(_whiteText);
    }
}

void Sfml::drawGrid()
{
    unsigned int maxWidth = _window.getSize().x;
    unsigned int maxHeight = _window.getSize().y;

    sf::RectangleShape cell(sf::Vector2f(1, 1));

    for (unsigned int y = 1; y < maxHeight - 1; y++)
    {
        for (unsigned int x = 2; x < maxWidth - 2; x++)
        {
            if ((x == (((maxWidth / 4.f) * 3) - 20) || x == (((maxWidth / 4.f) * 3) - 19)
            || y == 1 || y == 2 || y == 150 || y == 149 || y == ((maxHeight / 4) * 3) || y == ((maxHeight / 4) * 3 + 1))
            && (y >= 1) && (y <= (maxHeight / 4) * 3 + 1))
            {
                cell.setFillColor(sf::Color::White);
            }
            else
            {
                cell.setFillColor(sf::Color(50, 50, 50));
            }
            cell.setPosition(static_cast<float>(x), static_cast<float>(y));
            _window.draw(cell);
        }
    }

    int yOffset = 110;
    float xOffset;

    _yellowText.setCharacterSize(50);

    _yellowText.setString("ARCADE");
    xOffset = (maxWidth - 6) / 5.f;
    _yellowText.setPosition(xOffset, yOffset / 3.f);
    _window.draw(_yellowText);

    yOffset = 185;
    _yellowText.setCharacterSize(15);

    _yellowText.setString("GAMES");
    xOffset = (maxWidth - 5) / 7.f;
    _yellowText.setPosition(xOffset, yOffset);
    _window.draw(_yellowText);

    _yellowText.setString("GRAPHICS");
    xOffset = (maxWidth - 8) / 2.f;
    _yellowText.setPosition(xOffset, yOffset);
    _window.draw(_yellowText);
}

void Sfml::drawGameOrGraphics(
    int what, const std::vector<std::string> &item, int selected, int hover)
{
    float xOffset = 0;
    float yOffset = 250;
    float verticalSpacing = 40.f;
    sf::Vector2u windowSize = _window.getSize();

    for (size_t index = 0; index < item.size(); ++index)
    {
        _whiteText.setString(item[index]);
        _whiteText.setCharacterSize(15);

        if (static_cast<int>(index) == hover)
        {
            _whiteText.setFillColor(sf::Color::Cyan);
        }
        else if (static_cast<int>(index) == selected)
        {
            _whiteText.setFillColor(sf::Color::Green);
        }
        else
        {
            _whiteText.setFillColor(sf::Color::White);
        }

        if (what == 1)
        {
            xOffset = (windowSize.x - item[index].size() + 2) / 7.f;
        }
        else
        {
            xOffset = (windowSize.x - item[index].size() + 2) / 2.f;
        }

        _whiteText.setPosition(xOffset, yOffset + verticalSpacing * static_cast<float>(index));
        _window.draw(_whiteText);
    }
    _whiteText.setFillColor(sf::Color::White);
    _whiteText.setCharacterSize(12);
}

void Sfml::drawGameBindings()
{
    int maxHeight = _window.getSize().y;
    int yOffset = ((maxHeight / 4) * 3) + 15;
    int xOffset = 15;
    int OffsetHelp = 20;
    std::vector<std::string> helpTexts =
    {
        "LEFT/RIGHT: change selection table",
        "UP/DOWN:    change position on the table",
        "SELECT:        select the lib on your position",
        "ENTER:          launch the selected game with the selected graphic",
        "TAB:               switch graphic lib",
        "SHIFT TAB:   switch game lib"
    };

    _yellowText.setCharacterSize(15);
    for (size_t index = 0; index < helpTexts.size(); index++)
    {
        _yellowText.setString(helpTexts[index]);
        _yellowText.setPosition(xOffset, yOffset + (OffsetHelp * index));
        _window.draw(_yellowText);
    }
}

void Sfml::drawPlayerName(const std::string &playerName, bool typing)
{
    _whiteText.setCharacterSize(16);
    _whiteText.setString("Player name:");
    float xOffset = (_window.getSize().x - 12) - 160.f;
    _whiteText.setPosition(xOffset - 1, 45.f);

    _window.draw(_whiteText);

    if (typing)
    {
        _whiteText.setFillColor(sf::Color::Yellow);
    }
    _whiteText.setCharacterSize(20);
    _whiteText.setString(playerName);
    xOffset = (_window.getSize().x - playerName.size()) - 165.f;
    _whiteText.setPosition(xOffset, 80.f);

    _window.draw(_whiteText);
    _whiteText.setFillColor(sf::Color::White);
    _whiteText.setCharacterSize(12);
}

void Sfml::drawMenu(
    const std::vector<std::string> games, const std::vector<std::string> graphics,
    int selectedGame, int selectedGraphic, int hoverGame, int hoverGraphic,
    std::string playerName)
{
    drawGrid();
    drawGameBindings();
    drawGameOrGraphics(1, games, selectedGame, hoverGame);
    drawGameOrGraphics(2, graphics, selectedGraphic, hoverGraphic);

    if (hoverGame == -1 && hoverGraphic == -1)
    {
        drawPlayerName(playerName, true);
    }
    else
    {
        drawPlayerName(playerName, false);
    }
}

void getKeyTyping(std::vector<Event> &events, sf::Keyboard::Key key)
{
    if (key >= sf::Keyboard::A && key <= sf::Keyboard::Z)
    {
        char character = static_cast<char>('a' + (key - sf::Keyboard::A));
        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::TYPING, character));
    }
    else if (key == sf::Keyboard::BackSpace)
    {
        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::TYPING, '$'));
    }
}

std::vector<Event> Sfml::getEvents()
{
    std::vector<Event> events;
    sf::Event sfEvent;

    while (_window.pollEvent(sfEvent))
    {
        switch (sfEvent.type)
        {
            case sf::Event::Closed:
                events.push_back(Event(EventType::QUIT));
                break;
            case sf::Event::KeyReleased:
                switch (sfEvent.key.code)
                {
                    case sf::Keyboard::Comma:
                        events.push_back(Event(EventType::KEY_RELEASED, KeyCode::COMMA));
                        break;
                    default:
                        break;
                }
                break;
            case sf::Event::KeyPressed:
                switch (sfEvent.key.code)
                {
                    case sf::Keyboard::Up:
                        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::UP_ARROW));
                        break;
                    case sf::Keyboard::Down:
                        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::DOWN_ARROW));
                        break;
                    case sf::Keyboard::Left:
                        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::LEFT_ARROW));
                        break;
                    case sf::Keyboard::Right:
                        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::RIGHT_ARROW));
                        break;
                    case sf::Keyboard::Space:
                        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::SPACE));
                        break;
                    case sf::Keyboard::Enter:
                        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::ENTER));
                        break;
                    case sf::Keyboard::Comma:
                        events.push_back(Event(EventType::KEY_PRESSED, KeyCode::COMMA));
                        break;
                    case sf::Keyboard::Tab:
                        if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) || sf::Keyboard::isKeyPressed(sf::Keyboard::RShift))
                        {
                            events.push_back(Event(EventType::SWITCH_GAMES));
                        }
                        else
                        {
                            events.push_back(Event(EventType::SWITCH_GRAPHICS));
                        }
                        break;
                    case sf::Keyboard::Escape:
                        events.push_back(Event(EventType::QUIT));
                        break;
                    default:
                        getKeyTyping(events, sfEvent.key.code);
                        break;
                }
                break;
            default:
                break;
        }
    }
    return events;
}

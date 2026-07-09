/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Flappy
*/

#include "Flappy.hpp"

void Flappy::fly()
{
    if (_isJumping)
    {
        for (std::pair<int, int>& bird : _bird)
        {
            bird.second = bird.second - 2;
            _isJumping = false;
        }
    }
    else
    {
        for (std::pair<int, int>& bird : _bird)
        {
            bird.second = bird.second + 2;
        }
    }
}

void Flappy::spawnPipe()
{
    static int tick = 0;

    if ((tick % 6) != 0)
    {
        tick++;
        return;
    }

    srand(time(0));

    const int x_pipe = 39;
    int y_pipe = (rand() % 14) + 13;

    for (int y = y_pipe - 5; y >= 0; y--)
    {
        for (int x = 0; x < 3; x++)
        {
            _pipes.push_back({x_pipe - x, y});
        }
    }

    for (int y = y_pipe + 5; y <= 39; y++)
    {
        for (int x = 0; x < 3; x++)
        {
            _pipes.push_back({x_pipe - x, y});
        }
    }

    tick++;
}

void Flappy::movePipes()
{
    bool scoreAdded = false;

    for (auto it = _pipes.begin(); it != _pipes.end(); )
    {
        it->first -= 3;

        if (it->first < 0)
        {
            it = _pipes.erase(it);

            if (!scoreAdded)
            {
                scoreAdded = true;
                _score++;
            }
        }
        else
        {
            ++it;
        }
    }
}

void Flappy::collisions()
{
    for (std::pair<int, int>& bird : _bird)
    {
        for (const std::pair<int, int>& pipe : _pipes)
        {
            if (bird == pipe)
            {
                _over = true;
                return;
            }
        }
    }
}

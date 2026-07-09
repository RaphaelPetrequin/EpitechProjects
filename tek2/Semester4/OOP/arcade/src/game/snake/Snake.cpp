/*
** EPITECH PROJECT, 2025
** arcade
** File description:
** Snake
*/

#include "Snake.hpp"

void Snake::move()
{
    std::pair<int, int> head = _snake.back();

    head.first = head.first + _direction.first;
    head.second = head.second + _direction.second;

    if (head.first > 39 || head.first < 0 || head.second > 39 || head.second < 0)
    {
        _over = true;
        return;
    }

    if (eatItself(head))
    {
        _over = true;
        return;
    }

    if (eatApple(head))
    {
        _snake.push_back(head);
        _score++;
    }
    else
    {
        _snake.erase(_snake.begin());
        _snake.push_back(head);
    }
}

void Snake::spawnApple()
{
    srand(time(0));

    for (int i = 0; i < NB_APPLES; ++i)
    {
        bool appleSpawned = false;

        while (!appleSpawned)
        {
            int x = rand() % 40;
            int y = rand() % 40;

            bool collisionWithSnake = false;

            for (const std::pair<int, int>& segment : _snake)
            {
                if (segment.first == x && segment.second == y)
                {
                    collisionWithSnake = true;
                    break;
                }
            }

            if (!collisionWithSnake)
            {
                _apples.push_back({x, y});
                appleSpawned = true;
            }
        }
    }
}

bool Snake::eatApple(std::pair<int, int> head)
{
    for (auto it = _apples.begin(); it != _apples.end(); ++it)
    {
        if (*it == head)
        {
            _apples.erase(it);

            bool appleSpawned = false;

            while (!appleSpawned)
            {
                int x = rand() % 40;
                int y = rand() % 40;

                bool collisionWithSnake = false;

                for (const std::pair<int, int>& segment : _snake)
                {
                    if (segment.first == x && segment.second == y)
                    {
                        collisionWithSnake = true;
                        break;
                    }
                }

                if (!collisionWithSnake)
                {
                    _apples.push_back({x, y});
                    appleSpawned = true;
                }
            }
            return true;
        }
    }
    return false;
}

bool Snake::eatItself(std::pair<int, int> head)
{
    for (auto it = _snake.begin(); it != _snake.end(); ++it)
    {
        if (*it == head)
        {
            _snake.erase(it);
            return true;
        }
    }
    return false;
}

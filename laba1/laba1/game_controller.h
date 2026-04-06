#pragma once
#include "game_field.h"

struct GameController
{
    GameField field;
    int movesCount = 0;

    void run();
    std::size_t askFieldSize() const;
    int processInput() const;
};
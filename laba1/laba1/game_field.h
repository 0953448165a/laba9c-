#pragma once
#include <vector>
#include <cstddef>
#include <iostream>

struct GameField
{
    enum class State
    {
        Active,
        Win,
        UserQuit
    };

    std::size_t size = 0;
    std::vector<std::vector<int>> cells;
    std::size_t emptyRow = 0;
    std::size_t emptyCol = 0;
    State state = State::Active;

    void init(std::size_t n);
    bool canMove(std::size_t row, std::size_t col) const;
    bool operator&&(int tileNumber);
    bool checkWin() const;
};

std::ostream& operator<<(std::ostream& out, const GameField& field);
#include "game_field.h"
#include <iomanip>
#include <utility>
#include <stdexcept>

void GameField::init(std::size_t n)
{
    size = n;
    cells.assign(size, std::vector<int>(size, 0));

    int value = static_cast<int>(size * size - 1);

    for (std::size_t i = 0; i < size; ++i)
    {
        for (std::size_t j = 0; j < size; ++j)
        {
            if (i == size - 1 && j == size - 1)
            {
                cells[i][j] = 0;
            }
            else
            {
                cells[i][j] = value--;
            }
        }
    }

    emptyRow = size - 1;
    emptyCol = size - 1;
    state = State::Active;

    if (size % 2 == 0)
    {
        std::swap(cells[size - 1][0], cells[size - 1][1]);
    }
}

bool GameField::canMove(std::size_t row, std::size_t col) const
{
    if (row >= size || col >= size)
        return false;

    if (cells[row][col] == 0)
        return false;

    if (row > 0 && row - 1 == emptyRow && col == emptyCol)
        return true;

    if (row + 1 < size && row + 1 == emptyRow && col == emptyCol)
        return true;

    if (col > 0 && col - 1 == emptyCol && row == emptyRow)
        return true;

    if (col + 1 < size && col + 1 == emptyCol && row == emptyRow)
        return true;

    return false;
}

bool GameField::operator&&(int tileNumber)
{
    for (std::size_t i = 0; i < size; ++i)
    {
        for (std::size_t j = 0; j < size; ++j)
        {
            if (cells[i][j] == tileNumber)
            {
                if (!canMove(i, j))
                {
                    throw std::runtime_error("Цю фішку не можна перемістити");
                }

                std::swap(cells[i][j], cells[emptyRow][emptyCol]);
                emptyRow = i;
                emptyCol = j;
                return true;
            }
        }
    }

    throw std::runtime_error("Фішка з таким номером не знайдена");
}

bool GameField::checkWin() const
{
    int expected = static_cast<int>(size * size - 1);

    for (std::size_t i = 0; i < size; ++i)
    {
        for (std::size_t j = 0; j < size; ++j)
        {
            if (i == size - 1 && j == size - 1)
                return cells[i][j] == 0;

            if (cells[i][j] != expected)
                return false;

            --expected;
        }
    }

    return true;
}

std::ostream& operator<<(std::ostream& out, const GameField& field)
{
    out << "\nІгрове поле:\n";

    for (std::size_t i = 0; i < field.size; ++i)
    {
        for (std::size_t j = 0; j < field.size; ++j)
        {
            if (field.cells[i][j] == 0)
                out << std::setw(4) << "_";
            else
                out << std::setw(4) << field.cells[i][j];
        }
        out << '\n';
    }

    return out;
}
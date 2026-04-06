#include "game_controller.h"
#include "constants.h"
#include <iostream>
#include <limits>
#include <string>
#include <stdexcept>

std::size_t GameController::askFieldSize() const
{
    std::size_t n;

    while (true)
    {
        std::cout << "Введіть розмір поля ("
            << MIN_FIELD_SIZE << "-"
            << MAX_FIELD_SIZE << "): ";

        std::cin >> n;

        if (!std::cin)
        {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Помилка введення.\n";
            continue;
        }

        if (n >= MIN_FIELD_SIZE && n <= MAX_FIELD_SIZE)
            return n;

        std::cout << "Невірний розмір.\n";
    }
}

int GameController::processInput() const
{
    std::cout << "\nВведіть номер фішки (або пробіл для виходу): ";

    std::string input;
    std::getline(std::cin, input);

    if (input == " ")
        return 32;

    if (input.empty())
        throw std::runtime_error("Порожнє введення");

    try
    {
        return std::stoi(input);
    }
    catch (...)
    {
        throw std::runtime_error("Некоректне введення (не число)");
    }
}

void GameController::run()
{
    std::cout << "=== Гра П'ятнашки ===\n";

    std::size_t fieldSize = askFieldSize();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    field.init(fieldSize);
    movesCount = 0;
    field.state = GameField::State::Active;

    while (field.state == GameField::State::Active)
    {
        try
        {
            std::cout << field;

            int input = processInput();

            if (input == 32)
            {
                field.state = GameField::State::UserQuit;
                std::cout << "\nГру перервано користувачем.\n";
                break;
            }

            field&& input;
            ++movesCount;

            if (field.checkWin())
            {
                field.state = GameField::State::Win;
                std::cout << field;
                std::cout << "\nВи виграли за " << movesCount << " ходів!\n";
            }
        }
        catch (const std::exception& e)
        {
            std::cout << "Помилка: " << e.what() << "\n";
            std::cout << "Спробуйте ще раз.\n";
        }
    }
}
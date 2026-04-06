#include <windows.h>
#include "game_controller.h"

int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    GameController game;
    game.run();

    return 0;
}
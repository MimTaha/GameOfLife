#include <stdio.h>

#include <SDL2/SDL.h>

#include "GameOfLife.h"

int main() {
    GameOfLife game(800, 600, 8, 10);

    game.run();

    return 0;
}

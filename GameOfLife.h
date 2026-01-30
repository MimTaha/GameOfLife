#ifndef GAMEOFLIFE_H
#define GAMEOFLIFE_H

#include <stdlib.h>
#include <time.h>
#include <string.h>

#include <SDL2/SDL.h>

class GameOfLife {
  public:
    GameOfLife();
    GameOfLife(int width, int height, int cellSize, int fps);

    void initGrids();
    void randoizeGrid();
    void clearGrid();

    int countNeighbors(int x, int y);

    bool initialize();
    void run();
    void processInput();
    void update();
    void render();
    void cleanup();

    ~GameOfLife();

  private:
    bool *_grid = nullptr;
    bool *_nextGrid = nullptr;

    int _width = 800;
    int _height = 600;

    int _cellSize = 8;
    int _widthCell = _width / _cellSize;
    int _heightCell = _height / _cellSize;

    int _fps = 10;

    SDL_Window *_window = nullptr;
    SDL_Renderer *_render = nullptr;
    bool _isRunning = true;
    Uint32 _lastUpdateTime;
};

#endif // GAMEOFLIFE_H

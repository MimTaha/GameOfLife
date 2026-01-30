#include "GameOfLife.h"

GameOfLife::GameOfLife() {
    initGrids();
    initialize();
}

GameOfLife::GameOfLife(int width, int height, int cellSize, int fps)
    : _width(width), _height(height), _cellSize(cellSize), _fps(fps) {
    _widthCell = _width / _cellSize;
    _heightCell = _height / _cellSize;

    initGrids();
    initialize();
}

void GameOfLife::initGrids() {
    _grid = (bool *)malloc(sizeof(bool) * _widthCell * _heightCell);
    _nextGrid = (bool *)malloc(sizeof(bool) * _widthCell * _heightCell);

    randoizeGrid();
}

void GameOfLife::randoizeGrid() {
    srand(time(NULL));
    for (int i = 0; i < _widthCell; i++)
        for (int j = 0; j < _heightCell; j++)
            _grid[j * _widthCell + i] = (rand() % 10 == 0);
}

void GameOfLife::clearGrid() {
    for (int i = 0; i < _widthCell; i++)
        for (int j = 0; j < _heightCell; j++)
            _grid[j * _widthCell + i] = false;
}

int GameOfLife::countNeighbors(int x, int y) {
    int count = 0;

    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0)
                continue;

            int nx = x + dx;
            int ny = y + dy;

            if (nx < 0)
                nx = _widthCell - 1;
            if (nx >= _widthCell)
                nx = 0;

            if (ny < 0)
                ny = _heightCell - 1;
            if (ny >= _heightCell)
                ny = 0;

            if (_grid[ny * _widthCell + nx])
                count++;
        }
    }

    return count;
}

bool GameOfLife::initialize() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "SDL initialization failed: %s \n", SDL_GetError());
        return false;
    }

    SDL_SetHint(SDL_HINT_RENDER_VSYNC, "1");
    SDL_SetHint(SDL_HINT_RENDER_DRIVER, "opengl");

    _window = SDL_CreateWindow("My GameOfLife", SDL_WINDOWPOS_CENTERED,
                               SDL_WINDOWPOS_CENTERED, _width, _height,
                               SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!_window)
        return false;

    _render = SDL_CreateRenderer(_window, -1,
                                 SDL_RENDERER_ACCELERATED |
                                     SDL_RENDERER_PRESENTVSYNC |
                                     SDL_RENDERER_TARGETTEXTURE);
    if (!_render)
        return false;

    SDL_SetRenderDrawBlendMode(_render, SDL_BLENDMODE_NONE);

    _lastUpdateTime = SDL_GetTicks();

    return true;
}

void GameOfLife::run() {
    _lastUpdateTime = SDL_GetTicks();

    while (_isRunning) {
        Uint32 currentTime = SDL_GetTicks();

        processInput();

        if (currentTime - _lastUpdateTime > (1000 / _fps)) {
            update();
            _lastUpdateTime = currentTime;
        }

        render();

        SDL_Delay(10);
    }
}

void GameOfLife::processInput() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT)
            _isRunning = false;
    }
}

void GameOfLife::update() {
    for (int i = 0; i < _widthCell; i++) {
        for (int j = 0; j < _heightCell; j++) {
            int neighbors = countNeighbors(i, j);
            bool alive = _grid[j * _widthCell + i];

            if (alive)
                _nextGrid[j * _widthCell + i] =
                    (neighbors == 2 || neighbors == 3);
            else
                _nextGrid[j * _widthCell + i] = (neighbors == 3);
        }
    }

    memcpy(_grid, _nextGrid, sizeof(bool) * _widthCell * _heightCell);
}

void GameOfLife::render() {
    SDL_SetRenderDrawColor(_render, 0, 0, 0, 255);
    SDL_RenderClear(_render);

    SDL_SetRenderDrawColor(_render, 255, 255, 255, 255);
    SDL_Rect cell;
    for (int i = 0; i < _widthCell; i++) {
        for (int j = 0; j < _heightCell; j++) {
            if (_grid[j * _widthCell + i])
                cell = {i * _cellSize, j * _cellSize, _cellSize - 1,
                        _cellSize - 1};
            SDL_RenderFillRect(_render, &cell);
        }
    }

    SDL_RenderPresent(_render);
}

void GameOfLife::cleanup() {
    if (_render)
        SDL_DestroyRenderer(_render);
    if (_window)
        SDL_DestroyWindow(_window);
    SDL_Quit();
}

GameOfLife::~GameOfLife() { cleanup(); }

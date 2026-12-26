Implementation of a Noita-like element simulation in the SDL2 graphics library.

The application utilizes a 2D matrix that holds cells. Cells are lightweight structs that only contain necessary data. Each cell stores the same information, they are records, not objects. A cell holds the following:
    - Element ID: Determines the element the cell corresponds to;
    - Temperature: Determines the temperature of the cell;
    - Flags: State indicators (e.g. updated this tick, burning);

An element defines the properties and functions that can be applied to a cell. An element can range from water to fire to sand to stone, and more.
Cells can share the same element. The element a cell corresponds to is determined by its element ID, which accesses a lookup table of elements.

Changing a cell's element is simple, you merely have to modify the data that cell contains to the ID of the element you want.

Elements are like sets of rules, and cells select which set of rules they adhere to. 

An element holds the following:
    - Name: The string identifier of the element.
    - Density: The density of the element.
    - Flammable: If the element can be affected by the Fire element.
    - State: If the element is a solid, gas, or liquid.
    - Update Function Pointer: Points to the function that updates the element.

Element logic lives in free functions, example:
void updateWater(Grid& g, int x, int y);
void updateSand(Grid& g, int x, int y);
void updateFire(Grid& g, int x, int y);

With this setup, the grid update loop is simple:
Cell& c = grid.at(x, y);
Element& e = elements[c.element];
e.update(grid, x, y);

Inside these functions, you execute logic such as inspecting neighbors, and implementing reactions based on the properties those neighbors possess.

Classes are not required, functions can be defined in source files, each source file can have the update function and possible helper logic.

Color mapping is done by the renderer inside a color table. Element IDs correspond to a single color, or optionally, they can correspond to a grouping of colors that get randomized for visual effect.



























#include <SDL2/SDL.h>
#include <iostream>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

int main() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        std::cerr << "SDL_Init Error: " << SDL_GetError() << std::endl;
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("SDL2 Sandbox", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC );

    if (!window) {
        std::cerr << "SDL_CreateWindow Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    if (!renderer) {
        std::cerr << "SDL_CreateRenderer Error: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 1;
    }

    SDL_Event event;
    bool RUNNING = true;

    while (RUNNING) {

        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT: {
                    RUNNING = false;
                    break;
                } 
                case SDL_KEYDOWN: {
                    switch (event.key.keysym.sym) {
                        case SDLK_ESCAPE: { RUNNING = false; break; }
                        default: { break; }
                    }
                    break;
                }
                case SDL_KEYUP: {
                    switch (event.key.keysym.sym) {
                        default: { break; }
                    }
                    break;
                }
                default: { break; }
            }
        }

        SDL_SetRenderDrawColor(renderer, 30, 30, 30, 255);
        SDL_RenderClear(renderer);

        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

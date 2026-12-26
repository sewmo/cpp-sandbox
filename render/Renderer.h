#pragma once
#include <SDL2/SDL.h>
#include "../simulation/ElementID.h"

struct Grid;
struct EditorCommand;
struct BrushPreview;

class Renderer {
    public:
        Renderer(int width, int height, int cellSize);
        ~Renderer();;
        void render(Grid& grid, const BrushPreview& preview);
        void onResize();
        void setHeatMapEnabled(bool value);

    private:
        const SDL_Color getColor(int x, int y, ElementID id, int16_t temperature);    
        const SDL_Color mapTemperatureToColor(int16_t temperature);
        uint32_t hash(int x, int y, uint32_t seed);
        SDL_Window* window;
        SDL_Renderer* renderer;
        int cellSize;
        bool heatMap;
};
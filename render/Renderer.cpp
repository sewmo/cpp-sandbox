#include <SDL2/SDL.h>
#include <iostream>
#include <array>
#include <algorithm>
#include "Renderer.h"
#include "../simulation/Grid.h"
#include "../editor/BrushPreview.h"
#include "../simulation/ElementRegistry.h"
#include "../simulation/Element.h"

Renderer::Renderer(int width, int height, int cellSize) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) throw std::runtime_error(SDL_GetError());

    window = SDL_CreateWindow("SDL2 Sandbox", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, width, height, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!window) throw std::runtime_error(SDL_GetError());

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) throw std::runtime_error(SDL_GetError());

    this->cellSize = cellSize;
}

Renderer::~Renderer() {
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    SDL_Quit();
}

void Renderer::render(Grid& grid, const BrushPreview& preview) {
    SDL_SetRenderDrawColor(renderer, 35, 35, 35, 255);
    SDL_RenderClear(renderer);

    for (int y = 0; y < grid.getHeight(); y++) {
        for (int x = 0; x < grid.getWidth(); x++) {
            const Cell& c = grid.at(x, y);

            if (c.elementID == ELEMENT_EMPTY) continue;

            SDL_Color color = getColor(x, y, c.elementID, c.temperature);
            SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

            SDL_Rect rect = { x * cellSize, y * cellSize, cellSize, cellSize };

            SDL_RenderFillRect(renderer, &rect);
        }
    }

    if (preview.active) {
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        
        if (preview.style == BrushStyle::SQUARE_BRUSH) {
            int h = (preview.size * cellSize) / 2;
            SDL_Rect rect = { preview.x - h, preview.y - h, preview.size * cellSize, preview.size * cellSize };
            SDL_RenderDrawRect(renderer, &rect);
        } 

    }

    SDL_RenderPresent(renderer);
}

const SDL_Color Renderer::getColor(int x, int y, ElementID id, int16_t temperature) {
    static const std::array<SDL_Color, ELEMENT_COUNT> baseColors = {{
        SDL_Color{0, 0, 0, 255},      // EMPTY
        SDL_Color{242, 229, 109, 255},  // SAND
        SDL_Color{0, 102, 204, 255},    // WATER
        SDL_Color{127, 127, 127, 255}, // STONE
        SDL_Color{72, 245, 66, 255}, // ACID
        SDL_Color{70, 70, 70, 255} // SMOKE
    }};

    if (heatMap) return mapTemperatureToColor(temperature);

    if (id == ElementID::ELEMENT_EMPTY) return baseColors[id];

    // Apply Noise
    
    uint8_t visualHash = ElementRegistry::get(id).visualHash;
    uint8_t visualNoise = ElementRegistry::get(id).visualNoise;

    uint32_t h = hash(x, y, visualHash);

    int delta = (h & visualNoise) - visualNoise / 2;

    SDL_Color newColor = baseColors[static_cast<size_t>(id)];

    newColor.r = std::clamp<int>(newColor.r + delta, 0, 255);
    newColor.g = std::clamp<int>(newColor.g + delta, 0, 255);
    newColor.b = std::clamp<int>(newColor.b + delta, 0, 255);

    return newColor;
}

// DESCRIPTION: This function maps temperature to blue and red color values, where the maximum red is achieved at 1000 temperature, and the maximum blue at -1000.
const SDL_Color Renderer::mapTemperatureToColor(int16_t temperature) {
    int clampedTemp = std::clamp<int>(temperature, -100, 100) + 100;
    float normalized = clampedTemp / 200.0f; // Normalizes the clamed temperature to the interval [0, 1].

    uint8_t red = static_cast<uint8_t>(normalized * 255.0f);
    uint8_t blue = static_cast<uint8_t>((1.0f - normalized) * 255.0f);
    uint8_t green = static_cast<uint8_t>(std::min(normalized, 1.0f - normalized) * 2.0f * 255.0f);
    return SDL_Color{red, green, blue, 255};
}

// DESCRIPTION: This function resizes the view port.
void Renderer::onResize() {
    SDL_RenderSetViewport(renderer, nullptr);
    std::cout << "Renderer view port resized." << std::endl;
}

// DESCRIPTION:
void Renderer::setHeatMapEnabled(bool value) {
    heatMap = value;
}

uint32_t Renderer::hash(int x, int y, uint32_t seed) {
    uint32_t h = x * 374761393u + y * 668265263u + seed * 1442695040888963407u;
    h ^= h >> 13;
    h *= 1274126177u;
    return h;
}
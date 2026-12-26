#include <iostream>
#include "Simulation.h"
#include "ElementRegistry.h"
#include "Element.h"
#include "Grid.h"

Simulation::Simulation(int gridWidth, int gridHeight, bool debugMode)
    : grid(gridWidth, gridHeight), debug(debugMode) {}

void Simulation::update() {
    for (int y = grid.getHeight() - 1; y >= 0; y--) {
        for (int x = grid.getWidth() - 1; x >= 0; x--) {
            grid.at(x, y).updated = false;
        }
    }
    
    static bool flip = false;
    for (int y = grid.getHeight() - 1; y >= 0; y--) {
        if (flip) {
            for (int x = grid.getWidth() - 1; x >= 0; x--) {
                Cell& c = grid.at(x, y);
                if (c.updated) continue; 
                const Element& e = ElementRegistry::get(c.elementID);
                e.update(e, grid, x, y);
            }
        } else {
            for (int x = 0; x < grid.getWidth(); x++) {
                Cell& c = grid.at(x, y);
                if (c.updated) continue; 
                const Element& e = ElementRegistry::get(c.elementID);
                e.update(e, grid, x, y);
            }
        }
    }
    
    flip = !flip;
}

void Simulation::resetGrid() {
    for (int y = grid.getHeight() - 1; y >= 0; y--) {
        for (int x = grid.getWidth() - 1; x >= 0; x--) {
            grid.changeElement(x, y, ElementID::ELEMENT_EMPTY);
        }
    }
}

Grid& Simulation::getGrid() {
    return grid;
}

void Simulation::onResize(int newWidth, int newHeight) {
    grid.resize(newWidth, newHeight);
    std::cout << "Grid resized to: " << newWidth << " width & " << newHeight << " height " << std::endl;
}
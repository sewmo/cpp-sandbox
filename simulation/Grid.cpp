#include "Grid.h"
#include "Element.h"
#include "ElementRegistry.h"
#include <vector>
#include <iostream>
#include <algorithm>

Grid::Grid(int width, int height)
    : grid(height, std::vector<Cell>(width)), width(width), height(height) {}

// Returns the cell at the specified x and y parameters in the grid
Cell& Grid::at(int x, int y) {
    if (!isCellInBounds(x, y)) {
        throw std::out_of_range("Grid::at out of bounds");
    }
    return grid[y][x];
}

// Returns true if the x and y parameters are in the bounds of the grid
bool Grid::isCellInBounds(int x, int y) const {
    if (x < 0 || x >= width || y < 0 || y >= height) return false;
    return true;
}

// Returns true if cell (x, y) is empty, and in bounds.
bool Grid::isCellEmpty(int x, int y) {
    if (isCellInBounds(x, y) && isCellA(x, y, ElementID::ELEMENT_EMPTY)) {
        return true;
    }
    return false;
}

// Returns true if the cell from the first pair of (x, y) can displace/swap the cell from the second pair of (x, y)
bool Grid::canDisplace(int fromX, int fromY, int toX, int toY) {
    if (!isCellInBounds(toX, toY)) return false;
    if (!isCellInBounds(fromX, fromY)) return false;

    const Cell& from = at(fromX, fromY);
    const Cell& to = at(toX, toY);

    const Element& mover = ElementRegistry::get(from.elementID);
    const Element& target = ElementRegistry::get(to.elementID);

    if (target.id == ElementID::ELEMENT_EMPTY) { return true; }
    if (target.matterState == State::GAS) { return true; }
    if (mover.density <= target.density) { return false; }

    /*
    const float maxDensity = 255.f;
    const float diff = mover.density - target.density;

    const float probability = diff / maxDensity;

    return (rand() / (float)RAND_MAX) < probability;
    */
    return true;
} 

// Returns the width of the grid.
int Grid::getWidth() const {
    return width;
}

// Returns the height of the grid.
int Grid::getHeight() const {
    return height;
}

// Resizes the grid to the specified parameters.
void Grid::resize(int newWidth, int newHeight) {
    grid.resize(newHeight);
    for (auto &i : grid) {
        i.resize(newWidth);
    }
    width = newWidth;
    height = newHeight;
} 

// Swaps the cell with the first two x and y parameters, with the second cell.
void Grid::swapCells(int fromX, int fromY, int toX, int toY) {
    if (isCellInBounds(fromX, fromY) && isCellInBounds(toX, toY)) {
        std::swap(at(fromX, fromY), at(toX, toY));
    }
}

// Returns true if the cell at pair (x, y) is the specified id.
bool Grid::isCellA(int x, int y, ElementID id) {
    if (!isCellInBounds(x, y)) return false;
    if (at(x, y).elementID == id) return true;
    return false;
}

void Grid::changeElement(int x, int y, ElementID id) {
    if (!isCellInBounds(x, y)) return;
    at(x, y).elementID = id;
}

ElementID Grid::getElementAtCell(int x, int y) {
    return at(x, y).elementID;
}
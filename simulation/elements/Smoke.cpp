#include "../Grid.h"
#include "../Element.h"
#include "../movement/Vertical.h"
#include "../movement/Diagonal.h"
#include "../movement/Lateral.h"

bool rollDissipation(uint8_t probability) {
    if (probability == 0) return false;
    if (probability == 255) return true;

    return (rand() & 0xFF) < probability;
}


void tryDissipate(Grid& grid, int x, int y) {
    if (rollDissipation(1)) {
        grid.changeElement(x, y, ElementID::ELEMENT_EMPTY);
    }
}

void updateSmoke(const Element& element, Grid& grid, int x, int y) {
    tryDissipate(grid, x, y);
    if (!verticalMotion(grid, x, y, element.maxFallVelocity, element.gravity, element.gravityThreshold)) {
        if (!diagonalMotion(grid, x, y)) {
            lateralMotion(grid, x, y, element.lateralSpread);
        }
    }
}
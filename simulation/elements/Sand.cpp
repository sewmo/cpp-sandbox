#include "../Grid.h"
#include "../Element.h"
#include "../movement/Vertical.h"
#include "../movement/Diagonal.h"
#include "../movement/Lateral.h"
#include "../ElementRegistry.h"

void updateSand(const Element& element, Grid& grid, int x, int y) {
    if (!verticalMotion(grid, x, y, element.maxFallVelocity, element.gravity, element.gravityThreshold)) {
        diagonalMotion(grid, x, y);
    }
}


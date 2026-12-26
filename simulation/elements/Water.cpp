#include "../Grid.h"
#include "../Element.h"
#include "../movement/Vertical.h"
#include "../movement/Diagonal.h"
#include "../movement/Lateral.h"

void updateWater(const Element& element, Grid& grid, int x, int y) {
    if (!verticalMotion(grid, x, y, element.maxFallVelocity, element.gravity, element.gravityThreshold)) {
        if (!diagonalMotion(grid, x, y)) {
            lateralMotion(grid, x, y, element.lateralSpread);
        }
    }
}
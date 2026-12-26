#include "../Grid.h"
#include "../ElementRegistry.h"
#include "../Element.h"
#include <cstdlib>
#include <cstdint>
#include <iostream>

// Will attempt to move the cell vertically. Will return true when it is still able to move vertically, and false otherwise.
bool verticalMotion(Grid& grid, int x, int y, uint8_t maxFallVelocity, uint8_t gravity, uint8_t gravityThreshold) { 
    Cell* thisCell = &grid.at(x, y);

    // Accumulate gravity
    thisCell->gravityAccumulator = std::min<uint8_t>(thisCell->gravityAccumulator + gravity, 255);

    thisCell->isFalling = true;

    // Convert to velocity
    while (thisCell->gravityAccumulator >= gravityThreshold && thisCell->fallVelocity < maxFallVelocity) {
        thisCell->gravityAccumulator -= gravityThreshold;
        thisCell->fallVelocity++;
    } 

    int drop = thisCell->fallVelocity;

    int finalY = y;
    int verticalDirection = 1;

    if (ElementRegistry::get(thisCell->elementID).matterState == State::GAS) {
        verticalDirection = -1;
    } 

    // Determine how far we can go in the vertical direction up to 'drop' cells
    for (int dy = 1; dy <= drop; dy++) {
        int ny = y + (dy * verticalDirection);

        if (!grid.canDisplace(x, y, x, ny)) break;

        finalY = ny;
    }

    // Perform a swap with the last non-obstructed cell
    if (finalY != y) {
        grid.swapCells(x, y, x, finalY);
        thisCell = &grid.at(x, finalY);
        thisCell->updated = true;
        thisCell->isFalling = true;
        return true;
    } 

    // Check if falling is still possible.
    if (grid.canDisplace(x, finalY, x, finalY + verticalDirection)) {
        thisCell->isFalling = true;
        return true;
    } 

    // If there is a cell below this one that is falling, consider it as part of the falling stack.
    if (grid.isCellInBounds(x, finalY + verticalDirection) && grid.at(x, finalY + verticalDirection).isFalling && grid.isCellA(x, finalY + verticalDirection, thisCell->elementID)) {
        return true;
    }

    thisCell->fallVelocity = 0;
    thisCell->gravityAccumulator = 0;
    thisCell->isFalling = false;
    return false;    
}

#include "../Grid.h"
#include "../ElementRegistry.h"
#include "../Element.h"
#include <cstdlib>

// Will attempt to move the cell diagonally. Will return true when the cell is still able to move diagonally, and false otherwise.
bool diagonalMotion(Grid& grid, int x, int y) {

    int dirs[2] = {-1, 1};
    if (rand() & 1) std::swap(dirs[0], dirs[1]);

    int verticalDirection = 1;

    if (ElementRegistry::get(grid.at(x, y).elementID).matterState == State::GAS) {
        verticalDirection = -1;
    } 

    for (int dx : dirs) {
        int nx = x + dx;
        if (grid.canDisplace(x, y, nx, y + verticalDirection)) {
            grid.swapCells(x, y, nx, y + verticalDirection);
            grid.at(nx, y + verticalDirection).updated = true;
            if (grid.canDisplace(nx, y + verticalDirection, nx + dx, y + (verticalDirection + verticalDirection))) {
                return true;
            }
        }
    }

    return false;
}
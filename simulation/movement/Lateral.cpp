#include "../Grid.h"
#include <cstdlib>

// Will attempt to move the cell horizontally. Will return true when it is still able to move horizontally, and false otherwise.
bool lateralMotion(Grid& grid, int x, int y, int lateralSpread) {
    Cell* thisCell = &grid.at(x, y); 

    int dirs[2] = {-1, 1};
    if (rand() & 1) std::swap(dirs[0], dirs[1]);
    
    for (int dx : dirs) {
        int finalX = x;

        for (int step = 1; step <= lateralSpread; step++) {
            int nx = x + dx * step;

            if (!grid.isCellA(nx, y, ElementID::ELEMENT_EMPTY)) break; 

            finalX = nx;
        }

        if (finalX != x) {
            grid.swapCells(x, y, finalX, y);
            grid.at(finalX, y).updated = true;
            return true;
        }

    }

    return false;
}


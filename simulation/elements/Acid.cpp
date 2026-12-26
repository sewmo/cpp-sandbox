#include "../ElementRegistry.h"
#include "../Grid.h"
#include "../Element.h"
#include "../movement/Vertical.h"
#include "../movement/Diagonal.h"
#include "../movement/Lateral.h"

int acidStrengthThreshold = 5; // Acid will not release fumes if it corrodes below this strength.

static constexpr int OFFSETS[8][2] = {
    {-1, -1}, {0, -1}, {1, -1},
    {-1,  0},          {1,  0},
    {-1,  1}, {0,  1}, {1,  1}
};

bool rollCorrosion(uint8_t probability) {
    if (probability == 0) return false;
    if (probability == 255) return true;

    return (rand() & 0xFF) < probability;
}

void tryCorrode(Grid& grid, int x, int y) {
    Cell& acid = grid.at(x, y);
    
    int order[8] = {0, 1, 2, 3, 4, 5, 6, 7};

    // Fisher-Yates shuffle
    for (int i = 7; i > 0; i--) {
        int j = rand() % (i + 1);
        std::swap(order[i], order[j]);
    }

    for (int i = 0; i < 8; i++) {
        int dx = OFFSETS[order[i]][0];
        int dy = OFFSETS[order[i]][1];

        int nx = x + dx;
        int ny = y + dy;

        if (!grid.isCellInBounds(nx, ny)) continue;

        Cell& target = grid.at(nx, ny);

        if (target.elementID == ElementID::ELEMENT_ACID) continue;
        if (target.elementID == ElementID::ELEMENT_EMPTY) continue;

        uint8_t targetAcidReactivity = ElementRegistry::get(target.elementID).acidReactivity;
        
        if (rollCorrosion(targetAcidReactivity)) {
            if (target.elementID == ElementID::ELEMENT_WATER) {
                acid.acidStrength /= 5;
            } else {
                acid.acidStrength--;
            }
            
            if (acid.acidStrength > acidStrengthThreshold) {
                target.elementID = ElementID::ELEMENT_SMOKE;
            } else {
                target.elementID = ElementID::ELEMENT_EMPTY;
            }
        
            target.updated = true;

            if (acid.acidStrength == 0) {
                acid.elementID = ElementID::ELEMENT_SMOKE;
                acid.updated = true;
                return;
            }

            return;
        }

    }
}

void updateAcid(const Element& element, Grid& grid, int x, int y) {
    tryCorrode(grid, x, y);
    if (!verticalMotion(grid, x, y, element.maxFallVelocity, element.gravity, element.gravityThreshold)) {
        if (!diagonalMotion(grid, x, y)) {
            lateralMotion(grid, x, y, element.lateralSpread);
        }
    }
}

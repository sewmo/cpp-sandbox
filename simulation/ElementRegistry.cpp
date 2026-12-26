#include "ElementRegistry.h"
#include "Grid.h"
#include "Element.h"
#include <cassert>

void updateEmpty(const Element& element, Grid& grid, int x, int y);
void updateSand(const Element& element, Grid& grid, int x, int y);
void updateWater(const Element& element, Grid& grid, int x, int y);
void updateStone(const Element& element, Grid& grid, int x, int y);
void updateAcid(const Element& element, Grid& grid, int x, int y);
void updateSmoke(const Element& element, Grid& grid, int x, int y);

static const std::array<Element, ElementID::ELEMENT_COUNT> elements = {{
    { ELEMENT_EMPTY, "Empty", 0, 0, 0,   0,  0, 0, 10, 0, 0, GAS, &updateEmpty },
    { ELEMENT_SAND,  "Sand",  1, 4, 50,  8,  2, 0, 10, 20, 513, SOLID,  &updateSand  },
    { ELEMENT_WATER, "Water", 1, 2, 25, 10,  5, 0,  7, 10, 1634, LIQUID, &updateWater },
    { ELEMENT_STONE, "Stone", 0, 0, 255, 0,  0, 0,  1, 15, 9132, SOLID,  &updateStone },
    { ELEMENT_ACID,  "Acid",  1, 10, 35,  5,  2, 0,  0, 20, 61032, LIQUID, &updateAcid  },
    { ELEMENT_SMOKE, "Smoke", 1, 2, 1,  10,  5, 0,  0, 15, 7253, GAS,    &updateSmoke }
}};

const Element& ElementRegistry::get(ElementID id) {
    assert(id < ElementID::ELEMENT_COUNT);
    return elements[id];
}
#pragma once
#include "ElementID.h"

struct Cell {
    ElementID elementID = ElementID::ELEMENT_EMPTY; // What element does this cell adhere to?
    uint8_t fallVelocity = 0;                       // How many cells does this cell move downwards every tick?
    uint8_t gravityAccumulator = 0;                 // How much gravity has this cell accumulated? If this value exceeds a threshold, it increments velocity.
    uint8_t acidStrength = 10;                      // If this cell is acid, how much more can it corrode until it dissipates?
    int16_t temperature = 25;                       // What temperature does this cell exhibit?
    bool updated = false;                           // Has this cell been updated this tick?
    bool isFalling = false;                         // Is this cell accumulating gravity or velocity?
};
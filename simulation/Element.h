#pragma once
#include "ElementID.h"
#include <cstdint>
#include <string>

struct Grid;

enum State {
    SOLID,
    LIQUID,
    GAS
};

struct Element {
    ElementID id;                        // What ID does this element correspond to?
    const char* name;                    // What is the name of this element?
    uint8_t gravity;                     // How fast does this element accelerate downward? 
    uint8_t gravityThreshold;            // If the cell's accumulated gravity exceeds this threshold, velocity will be incremented.
    uint8_t density;                     // How dense is this element?
    uint8_t maxFallVelocity;             // What is the maximum amount of cells this element can move downwards every tick?
    uint8_t lateralSpread;               // How many cells does this element move sideways every tick?
    uint8_t flammability;                // If fire is adjacent to the cell, how likely is ignition this tick?
    uint8_t acidReactivity;              // If acid is adjacent to the cell, how likely is corrosion this tick?
    uint8_t visualNoise;                 // What is the width of the noise mask used for rendering this element?
    uint16_t visualHash;                 // What unique hash does this element use for generating noise?
    State matterState;                   // Is this element a solid, liquid or a gas?
    void (*update)(const Element& element, Grid& grid, int x, int y); // Where is the function that updates this element?
};
#pragma once
#include "../simulation/ElementID.h"
#include "BrushStyle.h"

struct EditorCommand {
    bool isPainting;
    int x;
    int y;
    uint8_t brushSize;
    uint8_t brushNoise;
    BrushStyle brushStyle;
    ElementID element;
};
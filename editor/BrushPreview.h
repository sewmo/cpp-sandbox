#pragma once
#include "../editor/BrushStyle.h"

struct BrushPreview {
    bool active = false;
    int x = 0;
    int y = 0;
    uint8_t size = 1;
    BrushStyle style;
};
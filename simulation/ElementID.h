#pragma once
#include <cstdint>
#include <cstddef>

enum ElementID : uint8_t {
    ELEMENT_EMPTY = 0,
    ELEMENT_SAND,
    ELEMENT_WATER,
    ELEMENT_STONE,
    ELEMENT_ACID,
    ELEMENT_SMOKE,
    ELEMENT_COUNT
};

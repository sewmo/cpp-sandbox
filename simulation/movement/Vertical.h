#include <cstdint>

struct Grid;

bool verticalMotion(Grid& grid, int x, int y, uint8_t maxFallSpeed, uint8_t gravity, uint8_t gravityThreshold);
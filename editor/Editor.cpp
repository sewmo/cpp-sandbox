#include "Editor.h"
#include "../simulation/Element.h"
#include "../simulation/Grid.h"
#include <cstdlib>

Editor::Editor(int cellSize)
    : cellSize(cellSize) {}

void Editor::apply(Grid& grid) {
    if (!preview.active) return;

    int roll;

    if (brushSize == 1) { grid.changeElement(cellX, cellY, element); return; }

    switch (brushStyle) {
        case BrushStyle::SQUARE_BRUSH: {
            int h = brushSize / 2;
            for (int dx = -h; dx <= h; dx++) {
                for (int dy = -h; dy <= h; dy++) {

                    roll = rand() % brushNoise;
                    if (roll != 0) continue;
                    int x = cellX + dx;
                    int y = cellY + dy;

                    grid.changeElement(x, y, element);
                }
            }
            break;
        }
        case BrushStyle::CIRCLE_BRUSH: {
            int radius = brushSize / 2;
            for (int dx = -radius; dx <= radius; dx++) {
                for (int dy = -radius; dy <= radius; dy++) {
                    if (dx*dx + dy*dy > radius*radius) continue;

                    roll = rand() % brushNoise;
                    if (roll != 0) continue;
                    int x = cellX + dx;
                    int y = cellY + dy;

                    grid.changeElement(x, y, element);
                }
            }
            break;
        }
    }
}

void Editor::updateFromCommand(const EditorCommand& cmd) {
    cursorX = cmd.x;
    cursorY = cmd.y;
    cellX = cmd.x / cellSize;
    cellY = cmd.y / cellSize;
    brushSize = cmd.brushSize;
    brushNoise = cmd.brushNoise;
    brushStyle = cmd.brushStyle;
    element = cmd.element;

    preview.active = cmd.isPainting;

    if (preview.active) {
        preview.x = cursorX;
        preview.y = cursorY;
        preview.size = brushSize;
        preview.style = brushStyle;
    }

}

const BrushPreview& Editor::getBrushPreview() const {
    return preview;
}
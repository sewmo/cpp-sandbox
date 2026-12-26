#pragma once
#include "EditorCommand.h"
#include "BrushPreview.h"

struct Grid;

class Editor {
    public:
        Editor(int cellSize);
        void updateFromCommand(const EditorCommand& cmd);
        void apply(Grid& grid);
        const BrushPreview& getBrushPreview() const;

    private:
        int cellSize;

        int cursorX;
        int cursorY;

        int cellX;
        int cellY;

        uint8_t brushSize;
        uint8_t brushNoise;
        BrushStyle brushStyle;
        ElementID element;
        BrushPreview preview;
};

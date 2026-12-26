#pragma once
#include <SDL2/SDL.h>
#include <optional>
#include "../simulation/ElementID.h"
#include "../editor/EditorCommand.h"

struct EditorCommand;

struct WindowResize {
    int width;
    int height;
};

class Handler {
    public:
        std::optional<EditorCommand> pollEditorCommand();
        std::optional<WindowResize> pollWindowResize();
        bool pollQuit() const;
        bool pollMouseDown() const;
        bool pollReset() const;
        bool pollHeatMap() const;
        void pollInput();

    private:
        ElementID nextElement(ElementID e);
        BrushStyle nextBrush(BrushStyle b);
        std::optional<WindowResize> pendingResize;
        ElementID selectedElement = ElementID::ELEMENT_SAND;
        BrushStyle selectedStyle = BrushStyle::SQUARE_BRUSH;
        uint8_t selectedSize = 5;
        uint8_t selectedNoise = 10;
        bool mouseDown = false;
        bool quitLoop = false;
        bool resetGrid = false;
        bool heatMap = false;

};
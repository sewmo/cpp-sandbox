#include "Handler.h"
#include "../editor/EditorCommand.h"

void Handler::pollInput() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_QUIT: {
                quitLoop = true;
                break;
            }
            case SDL_KEYDOWN: {
                switch (event.key.keysym.sym) {
                    case SDLK_ESCAPE: { quitLoop = true; break; }
                    
                    case SDLK_1: { selectedSize = std::min(selectedSize + 1, 255);  break; }
                    case SDLK_2: { selectedSize = std::max(selectedSize - 1, 1); break; }
                    case SDLK_q: { selectedNoise = std::min(selectedNoise + 1, 255); break; }
                    case SDLK_w: { selectedNoise = std::max(selectedNoise - 1, 1); break; }
                    case SDLK_z: { selectedElement = nextElement(selectedElement); break; }
                    case SDLK_x: { selectedStyle = nextBrush(selectedStyle); break; }
                    case SDLK_c: { heatMap = !heatMap; break; }

                    case SDLK_TAB: { resetGrid = true; break; }

                    default: { break; }
                }
                break;
            }
            case SDL_KEYUP: {
                switch (event.key.keysym.sym) {
                    case SDLK_TAB: { resetGrid = false; break; }
                    default: { break; }
                }
                break;
            }
            case SDL_MOUSEBUTTONDOWN: {
                mouseDown = true;
                break;
            }
            case SDL_MOUSEBUTTONUP: {
                mouseDown = false;
                break;
            }
            case SDL_WINDOWEVENT: {
                if (event.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
                    pendingResize = WindowResize{event.window.data1, event.window.data2};
                }
                break;
            }
            default: { break; }
        }
    }
}

std::optional<EditorCommand> Handler::pollEditorCommand() {


    int x, y;
    SDL_GetMouseState(&x, &y);

    return EditorCommand{mouseDown, x, y, selectedSize, selectedNoise, selectedStyle, selectedElement};
}

std::optional<WindowResize> Handler::pollWindowResize() {
    auto result = pendingResize;
    pendingResize.reset();
    return result;
}

bool Handler::pollQuit() const {
    return quitLoop;
}

bool Handler::pollMouseDown() const {
    return mouseDown;
}

bool Handler::pollReset() const {
    return resetGrid;
}

bool Handler::pollHeatMap() const {
    return heatMap;
}

ElementID Handler::nextElement(ElementID e) {
    return static_cast<ElementID>(
        (static_cast<int>(e) + 1) % ELEMENT_COUNT
    );
}

BrushStyle Handler::nextBrush(BrushStyle b) {
    return static_cast<BrushStyle>(
        (static_cast<int>(b) + 1) % BRUSH_COUNT
    );
}
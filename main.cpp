#include "simulation/Simulation.h"
#include "render/Renderer.h"
#include "input/Handler.h"
#include "editor/Editor.h"
#include <iostream>
#include <cstdlib>
#include <ctime>

bool DEBUG_MODE = false;
int WINDOW_WIDTH = 500;
int WINDOW_HEIGHT = 600;
int CELL_SIZE = 5;
int FPS = 500;

int main(int argc, const char *argv[]) {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    try {
        bool running = true;
        const unsigned int GRID_WIDTH = WINDOW_WIDTH / CELL_SIZE;
        const unsigned int GRID_HEIGHT = WINDOW_HEIGHT / CELL_SIZE;

        Handler handler;
        Editor editor(CELL_SIZE);
        Simulation simulation(GRID_WIDTH, GRID_HEIGHT, DEBUG_MODE);
        Renderer renderer(WINDOW_WIDTH, WINDOW_HEIGHT, CELL_SIZE);

        while (running) {
            handler.pollInput();

            bool quit = handler.pollQuit();
            if (quit) { running = false; break; }
        
            bool reset = handler.pollReset();
            if (reset) simulation.resetGrid();

            bool heatMap = handler.pollHeatMap();
            renderer.setHeatMapEnabled(heatMap);

            auto cmd = handler.pollEditorCommand();
            if (cmd) { 
                editor.updateFromCommand(*cmd);
                editor.apply(simulation.getGrid()); 
            }

            auto resize = handler.pollWindowResize();
            if (resize) {
                simulation.onResize(resize->width / CELL_SIZE, resize->height / CELL_SIZE);
                renderer.onResize();
            }

            simulation.update();
            renderer.render(simulation.getGrid(), editor.getBrushPreview());
            SDL_Delay(1000 / FPS);
        }
    } catch (const std::exception& error) {
        std::cerr << "Fatal error: " << error.what() << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
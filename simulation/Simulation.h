#pragma once
#include "Grid.h"

class Simulation {
    public:
        Simulation(int gridWidth, int gridHeight, bool debugMode);
        void onResize(int newWidth, int newHeight);
        void update();
        void resetGrid();
        Grid& getGrid();
    
    private:
        Grid grid;
        bool debug;
};  
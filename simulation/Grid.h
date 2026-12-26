#pragma once
#include "Cell.h"
#include <vector>

class Grid {
    public:
        Grid(int width, int height);
        Cell& at(int x, int y);
        int getWidth() const;
        int getHeight() const;
        void resize(int newWidth, int newHeight);
        
        bool isCellInBounds(int x, int y) const;
        bool isCellEmpty(int x, int y);
        bool isCellA(int x, int y, ElementID id);
        bool canDisplace(int fromX, int fromY, int toX, int toY);
        void swapCells(int fromX, int fromY, int toX, int toY);
        void changeElement(int x, int y, ElementID id);
        ElementID getElementAtCell(int x, int y);

    private:
        std::vector<std::vector<Cell>> grid;
        int width;
        int height;

};
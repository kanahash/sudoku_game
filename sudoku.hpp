#ifndef SUDOKU_HPP
#define SUDOKU_HPP

#include <iostream>

class Sudoku
{
    private:
        int grid[9][9];

    public:
        Sudoku();
        void print() const;

        bool isValid(int row, int col, int num) const;
        bool solve();

        void setGrid(const int input[9][9]);
};

#endif

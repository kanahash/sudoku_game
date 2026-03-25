#include "sudoku.hpp"

Sudoku::Sudoku()
{
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++)
            grid[i][j] = 0;
}

void Sudoku::print() const
{
    for (int i = 0; i < 9; i++) {
        if (i % 3 == 0)
            std::cout << "-------------------------\n";

        for (int j = 0; j < 9; j++) {
            if (j % 3 == 0)
                std::cout << "| ";
            std::cout << grid[i][j] << " ";
        }
        std::cout << "|\n";
    }
    std::cout << "-------------------------\n";
}

// そのマスに数字を置けるか
bool Sudoku::isValid(int row, int col, int num) const
{
    // 行
    for (int i = 0; i < 9; i++)
        if (i != col && grid[row][i] == num)
            return false;

    // 列
    for (int i = 0; i < 9; i++)
        if (i != row && grid[i][col] == num)
            return false;

    // 3x3ブロック
    int startRow = row - row % 3;
    int startCol = col - col % 3;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            int r = startRow + i;
            int c = startCol + j;

            if ((r != row || c != col) && grid[r][c] == num)
                return false;
        }
    }

    return true;
}

// バックトラッキング法
bool Sudoku::solve()
{
    for (int row = 0; row < 9; row++) {
        for (int col = 0; col < 9; col++) {
            if (grid[row][col] == 0) { // 空マス
                for (int num = 1; num <= 9; num++) {
                    if (isValid(row, col, num)) {
                        grid[row][col] = num;

                        if (solve())
                            return true;

                        grid[row][col] = 0; // 戻す
                    }
                }
                return false; // どれもダメ
            }
        }
    }
    return true; // 全部埋まった
}

void Sudoku::setGrid(const int input[9][9])
{
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++)
            grid[i][j] = input[i][j];
}

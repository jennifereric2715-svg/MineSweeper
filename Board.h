
#ifndef BOARD_H
#define BOARD_H

#include <iostream>
#include <vector>
using namespace std;

class Board
{
private:
    int rows;
    int cols;
    int totalMines;

    vector<vector<int>> hiddenBoard;
    vector<vector<char>> displayBoard;

    void placeMines();
    void calculateNeighborMines();

public:
    Board(int r = 9, int c = 9, int mines = 10);

    void initializeBoard();
    void printBoard();

    int getRows();
    int getCols();
    int getTotalMines();

    int getHiddenValue(int row, int col);
    char getDisplayValue(int row, int col);

    bool isValidCell(int row, int col);

    bool revealCell(int row, int col);
    bool flagCell(int row, int col);

    // Undo support
    vector<vector<char>> getDisplayBoard();
    void restoreDisplayBoard(vector<vector<char>> previousBoard);
};

#endif

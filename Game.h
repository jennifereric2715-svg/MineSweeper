
#ifndef GAME_H
#define GAME_H

#include "Board.h"
#include "Undo.h"

class Game
{
private:
    Board board;
    Undo undoManager;

    bool gameOver;

    bool checkWin();
    void reveal(int row, int col);
    void showInstructions();

public:
    Game();

    void start();
};

#endif

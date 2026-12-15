
#include <iostream>
#include "Board.h"
#include "Undo.h"

using namespace std;

int main()
{
    Board board;
    Undo undo;

    cout << "UNDO FUNCTIONALITY TEST\n";

    cout << "\nOriginal Board:\n";
    board.printBoard();

    // Find a safe cell
    int row = -1;
    int col = -1;

    for (int i = 0; i < board.getRows(); i++)
    {
        for (int j = 0; j < board.getCols(); j++)
        {
            if (board.getHiddenValue(i, j) != -1)
            {
                row = i;
                col = j;
                break;
            }
        }

        if (row != -1)
        {
            break;
        }
    }

    // Save state before revealing
    undo.saveState(board);

    board.revealCell(row, col);

    cout << "\nAfter Revealing a Cell:\n";
    board.printBoard();

    // Undo the move
    cout << "\nUndoing the Move:\n";

    undo.undoMove(board);

    board.printBoard();

    return 0;
}

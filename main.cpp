
#include <iostream>
#include "Board.h"

using namespace std;

int main()
{
    Board board;

    cout << "INITIAL BOARD:";
    board.printBoard();

    cout << "\nTesting reveal at row 1, column 1:\n";

    board.revealCell(0, 0);
    board.printBoard();

    cout << "\nTesting flag at row 2, column 2:\n";

    board.flagCell(1, 1);
    board.printBoard();

    cout << "\nTesting flag removal:\n";

    board.flagCell(1, 1);
    board.printBoard();

    cout << "\nTesting invalid position:\n";

    if (board.revealCell(15, 15) == false)
    {
        cout << "Invalid position correctly rejected.\n";
    }

    return 0;
}

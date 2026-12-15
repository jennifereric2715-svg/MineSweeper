
#include "Game.h"
#include "Cascade.h"
#include <iostream>

using namespace std;

Game::Game()
{
    gameOver = false;
}

void Game::showInstructions()
{
    cout << "\n========== MINESWEEPER ==========\n";
    cout << "Commands:\n";
    cout << "r row col  - Reveal a cell\n";
    cout << "f row col  - Flag or unflag a cell\n";
    cout << "u          - Undo previous move\n";
    cout << "q          - Quit game\n";
    cout << "================================\n";
}

bool Game::checkWin()
{
    int safeCells = board.getRows() * board.getCols()
                    - board.getTotalMines();

    int revealedCells = 0;

    for (int row = 0; row < board.getRows(); row++)
    {
        for (int col = 0; col < board.getCols(); col++)
        {
            char value = board.getDisplayValue(row, col);

            if (value != '#' && value != 'F')
            {
                revealedCells++;
            }
        }
    }

    return revealedCells == safeCells;
}

void Game::reveal(int row, int col)
{
    row--;
    col--;

    if (!board.isValidCell(row, col))
    {
        cout << "Invalid position! Try again.\n";
        return;
    }

    if (board.getDisplayValue(row, col) != '#')
    {
        cout << "This cell is already revealed or flagged.\n";
        return;
    }

    undoManager.saveState(board);

    if (board.getHiddenValue(row, col) == -1)
    {
        board.revealCell(row, col);

        cout << "\nBOOM! You hit a mine. Game Over!\n";

        // Reveal all remaining unflagged mines.
        for (int r = 0; r < board.getRows(); r++)
        {
            for (int c = 0; c < board.getCols(); c++)
            {
                if (board.getHiddenValue(r, c) == -1 &&
                    board.getDisplayValue(r, c) == '#')
                {
                    board.revealCell(r, c);
                }
            }
        }

        gameOver = true;
        return;
    }

    revealBFS(board, row, col);

    if (checkWin())
    {
        cout << "\nCongratulations! You won the game!\n";
        gameOver = true;
    }
}

void Game::start()
{
    char command;
    int row, col;

    showInstructions();

    while (!gameOver)
    {
        board.printBoard();

        cout << "\nEnter command: ";
        cin >> command;

        if (command == 'r' || command == 'R')
        {
            cin >> row >> col;
            reveal(row, col);
        }
        else if (command == 'f' || command == 'F')
        {
            cin >> row >> col;

            row--;
            col--;

            if (board.isValidCell(row, col))
            {
                char currentValue = board.getDisplayValue(row, col);

                if (currentValue == '#' || currentValue == 'F')
                {
                    // Save the state BEFORE changing the flag.
                    undoManager.saveState(board);

                    board.flagCell(row, col);
                }
                else
                {
                    cout << "Cannot flag a revealed cell.\n";
                }
            }
            else
            {
                cout << "Invalid position! Try again.\n";
            }
        }
        else if (command == 'u' || command == 'U')
        {
            undoManager.undoMove(board);
        }
        else if (command == 'q' || command == 'Q')
        {
            cout << "Game ended by player.\n";
            gameOver = true;
        }
        else
        {
            cout << "Invalid command! Try again.\n";
        }
    }

    board.printBoard();
}

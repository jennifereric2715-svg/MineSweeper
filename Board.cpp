
#include "Board.h"
#include <cstdlib>
#include <ctime>

// Constructor
Board::Board(int r, int c, int mines)
{
    rows = r;
    cols = c;
    totalMines = mines;

    srand(time(0));

    initializeBoard();
}

// Initialize both boards
void Board::initializeBoard()
{
    hiddenBoard.clear();
    displayBoard.clear();

    for (int i = 0; i < rows; i++)
    {
        vector<int> hiddenRow;
        vector<char> displayRow;

        for (int j = 0; j < cols; j++)
        {
            hiddenRow.push_back(0);
            displayRow.push_back('#');
        }

        hiddenBoard.push_back(hiddenRow);
        displayBoard.push_back(displayRow);
    }

    placeMines();
    calculateNeighborMines();
}

// Place mines randomly
void Board::placeMines()
{
    int placedMines = 0;

    while (placedMines < totalMines)
    {
        int row = rand() % rows;
        int col = rand() % cols;

        if (hiddenBoard[row][col] != -1)
        {
            hiddenBoard[row][col] = -1;
            placedMines++;
        }
    }
}

// Calculate neighboring mines
void Board::calculateNeighborMines()
{
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            if (hiddenBoard[i][j] == -1)
            {
                continue;
            }

            int mineCount = 0;

            for (int r = -1; r <= 1; r++)
            {
                for (int c = -1; c <= 1; c++)
                {
                    int newRow = i + r;
                    int newCol = j + c;

                    if (isValidCell(newRow, newCol))
                    {
                        if (hiddenBoard[newRow][newCol] == -1)
                        {
                            mineCount++;
                        }
                    }
                }
            }

            hiddenBoard[i][j] = mineCount;
        }
    }
}

// Display the board
void Board::printBoard()
{
    cout << "\n   ";

    for (int j = 0; j < cols; j++)
    {
        cout << j + 1 << " ";
    }

    cout << endl;

    for (int i = 0; i < rows; i++)
    {
        cout << i + 1 << "  ";

        for (int j = 0; j < cols; j++)
        {
            cout << displayBoard[i][j] << " ";
        }

        cout << endl;
    }
}

// Get number of rows
int Board::getRows()
{
    return rows;
}

// Get number of columns
int Board::getCols()
{
    return cols;
}

// Get total mines
int Board::getTotalMines()
{
    return totalMines;
}

// Get hidden board value
int Board::getHiddenValue(int row, int col)
{
    return hiddenBoard[row][col];
}

// Get displayed board value
char Board::getDisplayValue(int row, int col)
{
    return displayBoard[row][col];
}

// Check if cell is inside the board
bool Board::isValidCell(int row, int col)
{
    if (row >= 0 && row < rows && col >= 0 && col < cols)
    {
        return true;
    }

    return false;
}

// Reveal a cell
bool Board::revealCell(int row, int col)
{
    if (!isValidCell(row, col))
    {
        return false;
    }

    if (displayBoard[row][col] != '#')
    {
        return false;
    }

    int value = hiddenBoard[row][col];

    if (value == -1)
    {
        displayBoard[row][col] = '*';
    }
    else if (value == 0)
    {
        displayBoard[row][col] = '.';
    }
    else
    {
        displayBoard[row][col] = '0' + value;
    }

    return true;
}

// Place or remove a flag
bool Board::flagCell(int row, int col)
{
    if (!isValidCell(row, col))
    {
        return false;
    }

    if (displayBoard[row][col] == '#')
    {
        displayBoard[row][col] = 'F';
        return true;
    }

    if (displayBoard[row][col] == 'F')
    {
        displayBoard[row][col] = '#';
        return true;
    }

    return false;
}

// Return a copy of the displayed board
vector<vector<char>> Board::getDisplayBoard()
{
    return displayBoard;
}

// Restore an earlier displayed board
void Board::restoreDisplayBoard(vector<vector<char>> previousBoard)
{
    displayBoard = previousBoard;
}

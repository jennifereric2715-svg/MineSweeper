
#include "Benchmark.h"
#include "Board.h"
#include "Cascade.h"

#include <iostream>
#include <chrono>
#include <iomanip>
using namespace std;

// Count the number of revealed cells
int countRevealedCells(Board& board)
{
    int count = 0;

    for (int i = 0; i < board.getRows(); i++)
    {
        for (int j = 0; j < board.getCols(); j++)
        {
            if (board.getDisplayValue(i, j) != '#')
            {
                count++;
            }
        }
    }

    return count;
}

// Find the first empty cell
bool findEmptyCell(Board& board, int& row, int& col)
{
    for (int i = 0; i < board.getRows(); i++)
    {
        for (int j = 0; j < board.getCols(); j++)
        {
            if (board.getHiddenValue(i, j) == 0)
            {
                row = i;
                col = j;
                return true;
            }
        }
    }

    return false;
}

// Run BFS and DFS comparison
void runCascadeBenchmark()
{
    cout << "\n========== CASCADE BENCHMARK ==========\n";

    // Create one original board
    Board originalBoard(50, 50, 250);

    // Make two identical copies
    Board bfsBoard = originalBoard;
    Board dfsBoard = originalBoard;

    int startRow = -1;
    int startCol = -1;

    if (!findEmptyCell(originalBoard, startRow, startCol))
    {
        cout << "No empty starting cell found!\n";
        return;
    }

    cout << "\nBoard Size: 50 x 50";
    cout << "\nNumber of Mines: 250";
    cout << "\nStarting Cell: "
         << startRow + 1 << ", " << startCol + 1 << endl;

    // Measure BFS execution time
    auto bfsStart = chrono::high_resolution_clock::now();

    int bfsMaxSize = revealBFS(bfsBoard, startRow, startCol);

    auto bfsEnd = chrono::high_resolution_clock::now();

    double bfsTime =
        chrono::duration<double, milli>(bfsEnd - bfsStart).count();

    // Measure DFS execution time
    auto dfsStart = chrono::high_resolution_clock::now();

    int dfsMaxSize = revealDFS(dfsBoard, startRow, startCol);

    auto dfsEnd = chrono::high_resolution_clock::now();

    double dfsTime =
        chrono::duration<double, milli>(dfsEnd - dfsStart).count();

    // Count revealed cells
    int bfsRevealed = countRevealedCells(bfsBoard);
    int dfsRevealed = countRevealedCells(dfsBoard);

    // Display results
    cout << fixed << setprecision(6);

    cout << "\n---------- BFS RESULTS ----------\n";
    cout << "Execution Time: " << bfsTime << " ms\n";
    cout << "Maximum Queue Size: " << bfsMaxSize << endl;
    cout << "Cells Revealed: " << bfsRevealed << endl;

    cout << "\n---------- DFS RESULTS ----------\n";
    cout << "Execution Time: " << dfsTime << " ms\n";
    cout << "Maximum Stack Size: " << dfsMaxSize << endl;
    cout << "Cells Revealed: " << dfsRevealed << endl;

    cout << "\n---------- COMPARISON ----------\n";

    if (bfsRevealed == dfsRevealed)
    {
        cout << "Both algorithms revealed the same number of cells.\n";
    }
    else
    {
        cout << "Warning: Revealed cell counts are different!\n";
    }

    if (bfsTime < dfsTime)
    {
        cout << "BFS was faster in this run.\n";
    }
    else if (dfsTime < bfsTime)
    {
        cout << "DFS was faster in this run.\n";
    }
    else
    {
        cout << "Both algorithms had equal execution time.\n";
    }

    cout << "\n====================================\n";
}

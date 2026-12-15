
#include "Benchmark.h"
#include "Board.h"
#include "Cascade.h"

#include <iostream>
#include <chrono>
#include <iomanip>
using namespace std;

// Count revealed cells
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

// Find the zero cell with the largest cascade
bool findBestEmptyCell(Board& board, int& bestRow, int& bestCol)
{
    int largestCascade = 0;

    for (int i = 0; i < board.getRows(); i++)
    {
        for (int j = 0; j < board.getCols(); j++)
        {
            if (board.getHiddenValue(i, j) == 0)
            {
                Board testBoard = board;

                revealBFS(testBoard, i, j);

                int revealed = countRevealedCells(testBoard);

                if (revealed > largestCascade)
                {
                    largestCascade = revealed;
                    bestRow = i;
                    bestCol = j;
                }
            }
        }
    }

    return largestCascade > 0;
}

// Run repeated BFS and DFS comparison
void runCascadeBenchmark()
{
    const int TRIALS = 100;

    cout << "\n========== REPEATED CASCADE BENCHMARK ==========\n";

    // Create original board
    Board originalBoard(50, 50, 250);

    int startRow = -1;
    int startCol = -1;

    // Find the largest empty region
    if (!findBestEmptyCell(originalBoard, startRow, startCol))
    {
        cout << "No empty starting cell found!\n";
        return;
    }

    double totalBFSTime = 0;
    double totalDFSTime = 0;

    int maximumQueueSize = 0;
    int maximumStackSize = 0;

    int bfsRevealed = 0;
    int dfsRevealed = 0;

    // Run 100 trials
    for (int trial = 0; trial < TRIALS; trial++)
    {
        // Create identical board copies
        Board bfsBoard = originalBoard;
        Board dfsBoard = originalBoard;

        // Measure BFS
        auto bfsStart = chrono::high_resolution_clock::now();

        int currentQueueSize =
            revealBFS(bfsBoard, startRow, startCol);

        auto bfsEnd = chrono::high_resolution_clock::now();

        double bfsTime =
            chrono::duration<double, milli>(
                bfsEnd - bfsStart
            ).count();

        totalBFSTime += bfsTime;

        if (currentQueueSize > maximumQueueSize)
        {
            maximumQueueSize = currentQueueSize;
        }

        // Measure DFS
        auto dfsStart = chrono::high_resolution_clock::now();

        int currentStackSize =
            revealDFS(dfsBoard, startRow, startCol);

        auto dfsEnd = chrono::high_resolution_clock::now();

        double dfsTime =
            chrono::duration<double, milli>(
                dfsEnd - dfsStart
            ).count();

        totalDFSTime += dfsTime;

        if (currentStackSize > maximumStackSize)
        {
            maximumStackSize = currentStackSize;
        }

        // Count revealed cells
        bfsRevealed = countRevealedCells(bfsBoard);
        dfsRevealed = countRevealedCells(dfsBoard);
    }

    // Calculate average time
    double averageBFSTime = totalBFSTime / TRIALS;
    double averageDFSTime = totalDFSTime / TRIALS;

    // Display results
    cout << "\nBoard Size: 50 x 50";
    cout << "\nNumber of Mines: 250";

    cout << "\nStarting Cell: "
         << startRow + 1 << ", " << startCol + 1;

    cout << "\nTotal Trials: " << TRIALS << endl;

    cout << fixed << setprecision(6);

    cout << "\n---------- BFS RESULTS ----------\n";
    cout << "Average Execution Time: "
         << averageBFSTime << " ms\n";
    cout << "Maximum Queue Size: "
         << maximumQueueSize << endl;
    cout << "Cells Revealed: "
         << bfsRevealed << endl;

    cout << "\n---------- DFS RESULTS ----------\n";
    cout << "Average Execution Time: "
         << averageDFSTime << " ms\n";
    cout << "Maximum Stack Size: "
         << maximumStackSize << endl;
    cout << "Cells Revealed: "
         << dfsRevealed << endl;

    cout << "\n---------- FINAL COMPARISON ----------\n";

    if (bfsRevealed == dfsRevealed)
    {
        cout << "Both algorithms revealed the same number of cells.\n";
    }
    else
    {
        cout << "Warning: Revealed cell counts are different!\n";
    }

    if (averageBFSTime < averageDFSTime)
    {
        cout << "BFS was faster on average.\n";
    }
    else if (averageDFSTime < averageBFSTime)
    {
        cout << "DFS was faster on average.\n";
    }
    else
    {
        cout << "Both algorithms had equal average time.\n";
    }

    cout << "\n================================================\n";
}

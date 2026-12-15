
#include <iostream>
#include <cstdlib>
#include "Board.h"
#include "Cascade.h"

using namespace std;

int main()
{
    Board bfsBoard;
    Board dfsBoard;

    // Test BFS
    cout << "BFS CASCADE TEST\n";

    int bfsRow = -1;
    int bfsCol = -1;

    for (int i = 0; i < bfsBoard.getRows(); i++)
    {
        for (int j = 0; j < bfsBoard.getCols(); j++)
        {
            if (bfsBoard.getHiddenValue(i, j) == 0)
            {
                bfsRow = i;
                bfsCol = j;
                break;
            }
        }

        if (bfsRow != -1)
        {
            break;
        }
    }

    if (bfsRow != -1)
    {
        revealBFS(bfsBoard, bfsRow, bfsCol);
        bfsBoard.printBoard();
        cout << "\nBFS test completed.\n";
    }

    // Test DFS
    cout << "\nDFS CASCADE TEST\n";

    int dfsRow = -1;
    int dfsCol = -1;

    for (int i = 0; i < dfsBoard.getRows(); i++)
    {
        for (int j = 0; j < dfsBoard.getCols(); j++)
        {
            if (dfsBoard.getHiddenValue(i, j) == 0)
            {
                dfsRow = i;
                dfsCol = j;
                break;
            }
        }

        if (dfsRow != -1)
        {
            break;
        }
    }

    if (dfsRow != -1)
    {
        revealDFS(dfsBoard, dfsRow, dfsCol);
        dfsBoard.printBoard();
        cout << "\nDFS test completed.\n";
    }

    return 0;
}

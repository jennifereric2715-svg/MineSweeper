
#include "Cascade.h"
#include <iostream>
#include <queue>
#include <stack>
using namespace std;

// BFS using Queue
void revealBFS(Board& board, int row, int col)
{
    if (!board.isValidCell(row, col))
    {
        return;
    }

    if (board.getDisplayValue(row, col) != '#')
    {
        return;
    }

    if (board.getHiddenValue(row, col) == -1)
    {
        board.revealCell(row, col);
        return;
    }

    queue<pair<int, int>> q;

    board.revealCell(row, col);
    q.push(make_pair(row, col));

    while (!q.empty())
    {
        int currentRow = q.front().first;
        int currentCol = q.front().second;

        q.pop();

        if (board.getHiddenValue(currentRow, currentCol) != 0)
        {
            continue;
        }

        for (int r = -1; r <= 1; r++)
        {
            for (int c = -1; c <= 1; c++)
            {
                int newRow = currentRow + r;
                int newCol = currentCol + c;

                if (board.isValidCell(newRow, newCol))
                {
                    if (board.getDisplayValue(newRow, newCol) == '#')
                    {
                        if (board.getHiddenValue(newRow, newCol) != -1)
                        {
                            board.revealCell(newRow, newCol);

                            if (board.getHiddenValue(newRow, newCol) == 0)
                            {
                                q.push(make_pair(newRow, newCol));
                            }
                        }
                    }
                }
            }
        }
    }
}

// DFS using Stack
void revealDFS(Board& board, int row, int col)
{
    if (!board.isValidCell(row, col))
    {
        return;
    }

    if (board.getDisplayValue(row, col) != '#')
    {
        return;
    }

    if (board.getHiddenValue(row, col) == -1)
    {
        board.revealCell(row, col);
        return;
    }

    stack<pair<int, int>> s;

    board.revealCell(row, col);
    s.push(make_pair(row, col));

    while (!s.empty())
    {
        int currentRow = s.top().first;
        int currentCol = s.top().second;

        s.pop();

        if (board.getHiddenValue(currentRow, currentCol) != 0)
        {
            continue;
        }

        for (int r = -1; r <= 1; r++)
        {
            for (int c = -1; c <= 1; c++)
            {
                int newRow = currentRow + r;
                int newCol = currentCol + c;

                if (board.isValidCell(newRow, newCol))
                {
                    if (board.getDisplayValue(newRow, newCol) == '#')
                    {
                        if (board.getHiddenValue(newRow, newCol) != -1)
                        {
                            board.revealCell(newRow, newCol);

                            if (board.getHiddenValue(newRow, newCol) == 0)
                            {
                                s.push(make_pair(newRow, newCol));
                            }
                        }
                    }
                }
            }
        }
    }
}

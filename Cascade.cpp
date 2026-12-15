
#include "Cascade.h"
#include <queue>
#include <stack>
#include <utility>
using namespace std;

// BFS using Queue
int revealBFS(Board& board, int row, int col)
{
    if (!board.isValidCell(row, col))
    {
        return 0;
    }

    if (board.getDisplayValue(row, col) != '#')
    {
        return 0;
    }

    if (board.getHiddenValue(row, col) == -1)
    {
        board.revealCell(row, col);
        return 0;
    }

    queue<pair<int, int>> q;

    board.revealCell(row, col);
    q.push(make_pair(row, col));

    int maxSize = 1;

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

                                if ((int)q.size() > maxSize)
                                {
                                    maxSize = (int)q.size();
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    return maxSize;
}

// DFS using Stack
int revealDFS(Board& board, int row, int col)
{
    if (!board.isValidCell(row, col))
    {
        return 0;
    }

    if (board.getDisplayValue(row, col) != '#')
    {
        return 0;
    }

    if (board.getHiddenValue(row, col) == -1)
    {
        board.revealCell(row, col);
        return 0;
    }

    stack<pair<int, int>> s;

    board.revealCell(row, col);
    s.push(make_pair(row, col));

    int maxSize = 1;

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

                                if ((int)s.size() > maxSize)
                                {
                                    maxSize = (int)s.size();
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    return maxSize;
}

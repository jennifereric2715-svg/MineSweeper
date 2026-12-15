
#include "Undo.h"
#include <iostream>
using namespace std;

// Constructor
Undo::Undo()
{
    undoCount = 0;
}

// Save the current board before a move
void Undo::saveState(Board& board)
{
    // Keep only the latest 3 states
    if (previousStates.size() == 3)
    {
        stack<vector<vector<char>>> temporaryStack;

        // Move states into temporary stack
        while (!previousStates.empty())
        {
            temporaryStack.push(previousStates.top());
            previousStates.pop();
        }

        // Remove the oldest state
        temporaryStack.pop();

        // Restore the remaining states
        while (!temporaryStack.empty())
        {
            previousStates.push(temporaryStack.top());
            temporaryStack.pop();
        }
    }

    previousStates.push(board.getDisplayBoard());
}

// Restore the previous board
bool Undo::undoMove(Board& board)
{
    if (undoCount >= 3)
    {
        cout << "You have used all 3 undo chances!\n";
        return false;
    }

    if (previousStates.empty())
    {
        cout << "No previous move available to undo!\n";
        return false;
    }

    board.restoreDisplayBoard(previousStates.top());
    previousStates.pop();

    undoCount++;

    cout << "Undo successful!\n";
    cout << "Undo chances used: " << undoCount << "/3\n";

    return true;
}

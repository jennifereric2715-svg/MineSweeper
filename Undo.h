
#ifndef UNDO_H
#define UNDO_H

#include "Board.h"
#include <stack>
#include <vector>
using namespace std;

class Undo
{
private:
    stack<vector<vector<char>>> previousStates;
    int undoCount;

public:
    Undo();

    void saveState(Board& board);
    bool undoMove(Board& board);
};

#endif

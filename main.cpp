
#include <iostream>
#include "Game.h"
#include "Benchmark.h"

using namespace std;

int main()
{
    int choice;

    cout << "\n================================\n";
    cout << "       MINESWEEPER DSA\n";
    cout << "================================\n";

    cout << "\n1. Play Minesweeper";
    cout << "\n2. Run Cascade Benchmark";
    cout << "\n3. Exit";

    cout << "\n\nEnter your choice: ";
    cin >> choice;

    if (choice == 1)
    {
        Game game;
        game.start();
    }
    else if (choice == 2)
    {
        runCascadeBenchmark();
    }
    else if (choice == 3)
    {
        cout << "Thank you for playing!\n";
    }
    else
    {
        cout << "Invalid choice!\n";
    }

    return 0;
}

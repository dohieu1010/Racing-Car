#include <iostream>
#include "GameManager.h"

using namespace std;

int main()
{
    cout << "=== Car Racing Game - OOP Version ===" << endl;
    cout << "Initializing game with multiple STL containers..." << endl;

    // Tạo game manager
    GameManager game;

    // Khởi tạo game
    if (!game.initializeGame())
    {
        cerr << "Failed to initialize game!" << endl;
        return EXIT_FAILURE;
    }

    cout << "Game initialized successfully!" << endl;
    cout << "STL containers being used:" << endl;
    cout << "- vector<Car>: Managing opponent cars" << endl;
    cout << "- map<string, int>: Game statistics" << endl;
    cout << "- queue<PowerUp>: Power-up management" << endl;
    cout << "- set<int>: Achievement tracking" << endl;
    cout << "- stack<string>: Game messages" << endl;

    // Chạy game
    game.runGame();

    cout << "Game ended. Thank you for playing!" << endl;
    return EXIT_SUCCESS;
}

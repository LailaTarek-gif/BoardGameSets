// main.cpp
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "BoardGame_Framework.h" 
using namespace bgf;
using namespace std;

// ===== One function for each game =====

void playMisere() {
    auto board = make_shared<MisereBoard>();
    auto ui = make_shared<MisereConsoleUI>();
    bgf::GameEngine<char> game(board, ui->setup_players(), ui);
    game.run();
}

void playDiamond() {
    auto board = make_shared<DiamondBoard>();
    auto ui = make_shared<DiamondConsoleUI>();
    bgf::GameEngine<char> game(board, ui->setup_players(), ui);
    game.run();
}

// ===== Main menu =====

int main() {
    while (true) {
        cout << "\n===== Board Games =====\n"
             << "1. SUS\n"
             << "2. Four-in-a-row\n"
             << "3. 5x5 Tic-Tac-Toe\n"
             << "4. Word Tic-Tac-Toe\n"
             << "5. Misere Tic-Tac-Toe\n"
             << "6. Diamond Tic-Tac-Toe\n"
             << "7. 4x4 Tic-Tac-Toe\n"
             << "8. Pyramid Tic-Tac-Toe\n"
             << "0. Exit\n> ";

        int choice;
        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(1000, '\n');
            choice = -1;
        }

        if (choice == 0) break;

        switch (choice) {
        case 1: 
        case 2: 
        case 3: 
        case 4: 
        case 5: playMisere(); break;
        case 6: playDiamond(); break;
        case 7: 
        case 8:
            cout << "This game is not added yet.\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    }
}

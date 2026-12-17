// main.cpp
#include "SUS_Game.h"
#include "FourInARow.h"
#include "Misere_Game.h"
#include "Diamond_Game.h"
#include "fourbyfour.h"
#include "Pyramid.h"
#include "Numerical_Game.h"
#include "Infinity_Game.h"
#include "Memory_Game.h"
#include "BoardGame_Framework.h" 
using namespace bgf;
using namespace std;

// ===== functions =====

void playSUS() {
    auto board = make_shared<SUSBoard>();
    auto ui = make_shared<SUSConsoleUI>(*board);
    bgf::GameEngine<char> game(board, ui->setup_players(), ui);
    game.run();
}

void playFourInARow() {
    auto board = make_shared<FourBoard>();
    auto ui = make_shared<FourConsoleUI>();
    bgf::GameEngine<char> game(board, ui->setup_players(), ui);
    game.run();
}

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

void playFourByFour() {
    auto board = make_shared<FourByFourBoard>();
    auto ui = make_shared<FourByFourUI>();
    bgf::GameEngine<char> game(board, ui->setup_players(), ui);
    game.run();
}

void playPyramid() {
    auto board = make_shared<PyramidBoard>();
    auto ui = make_shared<PyramidConsoleUI>();
    bgf::GameEngine<char> game(board, ui->setup_players(), ui);
    game.run();
}

void playNumerical() {
    auto board = make_shared<NumericalBoard>();
    auto ui = make_shared<NumericalUI>();
    GameEngine<int> game(board, ui->setup_players(), ui);
    game.run();
}

void playInfinity() {
    auto board = make_shared<InfinityBoard>();
    auto ui = make_shared<InfinityUI>();
    GameEngine<char> game(board, ui->setup_players(), ui);
    game.run();
}

void playMemory() {
    auto board = make_shared<MemoryTicTacToeBoard>();
    auto ui = make_shared<MemoryUI>();
    auto players = ui->setup_players();
    GameEngine<char> engine(board, players, ui);
    engine.run();
}

// ===== Main menu =====

int main() {
    while (true) {
        cout << "\n===== Board Games =====\n"
             << "1. SUS\n"
             << "2. Four-in-a-row\n"
             << "5. Misere Tic-Tac-Toe\n"
             << "6. Diamond Tic-Tac-Toe\n"
             << "7. 4x4 Tic-Tac-Toe\n"
             << "8. Pyramid Tic-Tac-Toe\n"
             << "9. Numerical Tic-Tac-Toe\n"
             << "11. Infinity Tic-Tac-Toe\n" 
             << "13. Memory Tic-Tac-Toe\n"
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
        case 1: playSUS(); break;
        case 2: playFourInARow(); break; 
        case 5: playMisere(); break;
        case 6: playDiamond(); break;
        case 7: playFourByFour(); break;
        case 8: playPyramid(); break;
        case 9: playNumerical(); break;
        case 11: playInfinity(); break;
        case 13: playMemory(); break; 
            cout << "This game is not added yet.\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    }
}

#include "SUS_Game.h"
#include "FourInARow.h"

// ===== One function for each game =====

void playSUS() {
    auto board = make_shared<SUSBoard>();
    auto ui = make_shared<SUSConsoleUI>(*board);
    GameEngine<char> game(board, ui->setup_players(), ui);
    game.run();
}

void playFourInARow() {
    auto board = make_shared<FourBoard>();
    auto ui = make_shared<FourConsoleUI>();
    GameEngine<char> game(board, ui->setup_players(), ui);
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
        case 1: playSUS(); break;
        case 2: playFourInARow(); break;
        case 3: case 4: case 5: case 6: case 7: case 8:
            cout << "This game is not added yet.\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    }
}

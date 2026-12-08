#include "InfinityUI.h"
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string>

InfinityUI::InfinityUI()
    : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> InfinityUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        if (type == PlayerType::HUMAN)
            return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);

        if (type == PlayerType::AI)
            display_message("Smart AI is not available yet, using Random.");
        return make_shared<RandomPlayer<char>>(name, symbol);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<Move<char>> InfinityUI::get_human_move(const Player<char>& player) {
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter row and column (0-2): ";

    int x, y;
    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }
    return Move<char>(x, y, player.get_symbol());
}

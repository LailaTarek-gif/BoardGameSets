#include "NumericalUI.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>

NumericalUI::NumericalUI()
    : bgf::ConsoleUI<int>(3) {
}

void NumericalUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;
    int rows = static_cast<int>(matrix.size());
    int columns = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";
    for (int j = 0; j < columns; ++j)
        std::cout << std::setw(cell_width) << j << "  ";
    std::cout << "\n   " << std::string((cell_width + 2) * columns, '-') << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < columns; ++j) {
            if (matrix[i][j] == 0)
                std::cout << std::setw(cell_width) << ' ' << " |";
            else
                std::cout << std::setw(cell_width) << matrix[i][j] << " |";
        }
        std::cout << "\n   " << std::string((cell_width + 2) * columns, '-') << "\n";
    }
    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        if (type == bgf::PlayerType::HUMAN)
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);

        if (type == bgf::PlayerType::AI)
            display_message("Smart AI is not available yet, using Random.");
        return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
    };

    // symbol 1 = odd numbers, symbol 2 = even numbers
    return {
        create_player("Player 1 (odd)", 1),
        create_player("Player 2 (even)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalUI::get_human_move(const bgf::Player<int>& player) {
    bool odd = (player.get_symbol() == 1);
    std::cout << "\n" << player.get_name() << ", you can use: "
              << (odd ? "1, 3, 5, 7, 9" : "2, 4, 6, 8") << "\n"
              << "Enter row (0-2), column (0-2) and number: ";

    int x, y, num;
    while (!(std::cin >> x >> y >> num) || x < 0 || x > 2 || y < 0 || y > 2
           || num < 1 || num > 9 || (num % 2 == 1) != odd) {
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Try again: ";
    }
    return bgf::Move<int>(x, y, num);
}

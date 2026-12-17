#include "Memory_Game.h"
#include <iostream>
#include <limits>

// ==================== MemoryTicTacToeBoard ====================

namespace bgf {

    MemoryTicTacToeBoard::MemoryTicTacToeBoard(char blank, char hidden)
        : Board<char>(3, 3, blank), blank_char(blank), hidden_char(hidden) {
    }

    bool MemoryTicTacToeBoard::has_three_in_a_row(char symbol) const {
        if (symbol == blank_char || symbol == hidden_char) return false;

        // Rows and columns
        for (int i = 0; i < 3; ++i) {
            if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol) {
                return true;
            }
            if (board[0][i] == symbol && board[1][i] == symbol && board[2][i] == symbol) {
                return true;
            }
        }

        // Main and anti-diagonals
        if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol) {
            return true;
        }
        if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol) {
            return true;
        }

        return false;
    }

    bool MemoryTicTacToeBoard::update_board(const Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();
        char sym = move.get_symbol();

        if (!in_bounds(x, y)) return false;
        if (sym == blank_char || sym == hidden_char) return false;
        if (board[x][y] != blank_char) return false;

        board[x][y] = sym;
        ++n_moves;
        return true;
    }

    bool MemoryTicTacToeBoard::is_win(const Player<char>& player) const {
        return has_three_in_a_row(player.get_symbol());
    }

    bool MemoryTicTacToeBoard::is_draw(const Player<char>& player) const {
        if (is_win(player)) return false;
        return n_moves >= rows * columns;
    }

    bool MemoryTicTacToeBoard::undo_move(const Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();

        if (!in_bounds(x, y)) return false;
        if (board[x][y] == blank_char) return false;
        if (move.get_symbol() != blank_char && board[x][y] != move.get_symbol()) {
            return false;
        }

        board[x][y] = blank_char;
        --n_moves;
        return true;
    }

    std::unique_ptr<Board<char>> MemoryTicTacToeBoard::clone() const {
        return std::make_unique<MemoryTicTacToeBoard>(*this);
    }

    std::vector<Move<char>> MemoryTicTacToeBoard::get_valid_moves(char symbol) const {
        std::vector<Move<char>> moves;
        if (has_three_in_a_row('X') || has_three_in_a_row('O') || n_moves >= rows * columns) {
            return moves;
        }

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == blank_char) {
                    moves.emplace_back(i, j, symbol);
                }
            }
        }
        return moves;
    }

    std::vector<std::vector<char>> MemoryTicTacToeBoard::get_display_matrix() const {
        std::vector<std::vector<char>> display(rows, std::vector<char>(columns, blank_char));
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                display[i][j] = (board[i][j] == blank_char) ? blank_char : hidden_char;
            }
        }
        return display;
    }

} // namespace bgf

// ==================== MemoryUI ====================
MemoryUI::MemoryUI()
    : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> MemoryUI::setup_players() {
    // Builds one player: asks for a name and a type (Human or Random computer)
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);

        cout << "Choose " << label << " type:\n1. Human\n2. Random Computer\n> ";
        int choice;
        while (!(cin >> choice) || choice < 1 || choice > 2) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2)
            return make_shared<RandomPlayer<char>>(name, symbol);
        return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
    };

    cout << "Memory Tic-Tac-Toe: every mark is hidden right after it is placed.\n"
              << "Remember where everyone played!\n";

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

optional<Move<char>> MemoryUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and column (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    // The board rejects a move on an occupied (hidden) cell, and the engine asks again
    return Move<char>(x, y, player.get_symbol());
}

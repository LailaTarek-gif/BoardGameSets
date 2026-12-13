#include "BoardGame_Framework.h"

#include <iostream>
#include <vector>

class NumericalBoard : public bgf::Board<int> {
private:
    bool used[10];
    int movesCount;
    int lastPlayer;

    // Player 1 = odd numbers, Player 2 = even numbers
    static int player_of(int number) {
        return (number % 2 == 1) ? 1 : 2;
    }

    // True if any complete row/column/diagonal sums to 15
    bool has_line_15() const {
        auto full15 = [](int a, int b, int c) {
            return a != 0 && b != 0 && c != 0 && (a + b + c == 15);
        };

        for (int i = 0; i < 3; ++i) {
            if (full15(board[i][0], board[i][1], board[i][2])) return true;
            if (full15(board[0][i], board[1][i], board[2][i])) return true;
        }
        if (full15(board[0][0], board[1][1], board[2][2])) return true;
        if (full15(board[0][2], board[1][1], board[2][0])) return true;
        return false;
    }

public:
    NumericalBoard()
        : bgf::Board<int>(3, 3, 0), movesCount(0), lastPlayer(0) {
        for (int n = 0; n < 10; ++n) used[n] = false;
    }

    bool update_board(const bgf::Move<int>& move) override {
        int r = move.get_x();
        int c = move.get_y();
        int number = move.get_symbol();

        if (!in_bounds(r, c) || number < 1 || number > 9) return false;
        if (board[r][c] != 0 || used[number]) return false;

        board[r][c] = number;
        used[number] = true;
        ++movesCount;
        n_moves = movesCount;
        lastPlayer = player_of(number);
        return true;
    }

    bool is_win(int player) const {
        return lastPlayer == player && has_line_15();
    }
    bool is_win(const bgf::Player<int>& player) const override {
        return is_win(player.get_symbol());
    }

    bool is_draw(int /*player*/) const {
        return movesCount == 9 && !has_line_15();
    }
    bool is_draw(const bgf::Player<int>& player) const override {
        return is_draw(player.get_symbol());
    }

    bool is_lose(int player) const {
        return is_win(player == 1 ? 2 : 1);
    }
    bool is_lose(const bgf::Player<int>& player) const override {
        return is_lose(player.get_symbol());
    }

    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override {
        std::vector<bgf::Move<int>> moves;
        if (symbol != 1 && symbol != 2) return moves;

        for (int n = symbol; n <= 9; n += 2) {
            if (used[n]) continue;
            for (int r = 0; r < rows; ++r) {
                for (int c = 0; c < columns; ++c) {
                    if (board[r][c] == 0) {
                        moves.push_back(bgf::Move<int>(r, c, n));
                    }
                }
            }
        }
        return moves;
    }

    std::vector<std::vector<int>> get_display_matrix() const override {
        return board;
    }
};

void print_matrix(const std::vector<std::vector<int>>& matrix) {
    std::cout << "  0 1 2\n";
    for (int r = 0; r < 3; ++r) {
        std::cout << r << " ";
        for (int c = 0; c < 3; ++c)
            std::cout << " " << (matrix[r][c] == 0 ? '.' : char('0' + matrix[r][c]));
        std::cout << "\n";
    }
}

int main() {
    NumericalBoard board;

    board.update_board(bgf::Move<int>(0, 0, 1));
    board.update_board(bgf::Move<int>(0, 1, 2));
    board.update_board(bgf::Move<int>(1, 1, 5));
    board.update_board(bgf::Move<int>(2, 0, 9));
    print_matrix(board.get_display_matrix());

    std::cout << "Player 1 win? " << (board.is_win(1) ? "yes" : "no") << "\n";
    std::cout << "Player 2 win? " << (board.is_win(2) ? "yes" : "no") << "\n";
    std::cout << "Draw? "         << (board.is_draw(1) ? "yes" : "no") << "\n";
    std::cout << "Valid moves for player 1: " << board.get_valid_moves(1).size() << "\n";
    std::cout << "Valid moves for player 2: " << board.get_valid_moves(2).size() << "\n";
    return 0;
}

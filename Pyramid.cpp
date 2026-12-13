#include "Pyramid.h"

#include <algorithm>
#include <array>
#include <limits>

namespace bgf {

    namespace {
        struct Cell {
            int r;
            int c;
        };

       
        constexpr std::array<std::array<Cell, 3>, 7> WIN_LINES = {{
            // Horizontal
            {{ {1, 1}, {1, 2}, {1, 3} }},
            {{ {2, 0}, {2, 1}, {2, 2} }},
            {{ {2, 1}, {2, 2}, {2, 3} }},
            {{ {2, 2}, {2, 3}, {2, 4} }},
            // Vertical
            {{ {0, 2}, {1, 2}, {2, 2} }},
            // Diagonals
            {{ {0, 2}, {1, 1}, {2, 0} }},
            {{ {0, 2}, {1, 3}, {2, 4} }}
        }};
    } // namespace

    PyramidBoard::PyramidBoard(char blank)
        : Board<char>(3, 5, blank), blank_symbol(blank) {
    }

    bool PyramidBoard::is_pyramid_cell(int x, int y) {
        if (x == 0) return y == 2;
        if (x == 1) return y >= 1 && y <= 3;
        if (x == 2) return y >= 0 && y <= 4;
        return false;
    }

    bool PyramidBoard::has_three_in_a_row(char symbol) const {
        for (const auto& line : WIN_LINES) {
            if (board[line[0].r][line[0].c] == symbol &&
                board[line[1].r][line[1].c] == symbol &&
                board[line[2].r][line[2].c] == symbol) {
                return true;
            }
        }
        return false;
    }

    bool PyramidBoard::update_board(const Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();
        char sym = move.get_symbol();

        if (!in_bounds(x, y) || !is_pyramid_cell(x, y)) {
            return false;
        }
        if (sym == blank_symbol) {
            return false;
        }
        if (board[x][y] != blank_symbol) {
            return false;
        }

        board[x][y] = sym;
        ++n_moves;
        return true;
    }

    bool PyramidBoard::undo_move(const Move<char>& move) {
        int x = move.get_x();
        int y = move.get_y();

        if (!in_bounds(x, y) || !is_pyramid_cell(x, y)) {
            return false;
        }
        if (board[x][y] == blank_symbol) {
            return false;
        }

        board[x][y] = blank_symbol;
        --n_moves;
        return true;
    }

    bool PyramidBoard::is_win(const Player<char>& player) const {
        return has_three_in_a_row(player.get_symbol());
    }

    bool PyramidBoard::is_draw(const Player<char>& player) const {
        if (has_three_in_a_row('X') || has_three_in_a_row('O')) {
            return false;
        }
        return n_moves >= 9;
    }

    bool PyramidBoard::game_is_over(const Player<char>& player) const {
        return is_win(player) || is_lose(player) || is_draw(player);
    }

    std::unique_ptr<Board<char>> PyramidBoard::clone() const {
        auto copy = std::make_unique<PyramidBoard>(blank_symbol);
        copy->board = this->board;
        copy->n_moves = this->n_moves;
        return copy;
    }

    std::vector<Move<char>> PyramidBoard::get_valid_moves(char symbol) const {
        std::vector<Move<char>> moves;
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < columns; ++c) {
                if (is_pyramid_cell(r, c) && board[r][c] == blank_symbol) {
                    moves.emplace_back(r, c, symbol);
                }
            }
        }
        return moves;
    }


    class PyramidAIPlayer : public Player<char> {
    private:
        char opponent_symbol;

        int minimax(PyramidBoard& sim_board, int depth, bool is_maximizing) const {
            Player<char> ai_view("AI", this->symbol, PlayerType::AI);
            Player<char> opp_view("Opp", opponent_symbol, PlayerType::HUMAN);

            if (sim_board.is_win(ai_view)) return 100 - depth;
            if (sim_board.is_win(opp_view)) return depth - 100;
            if (sim_board.is_draw(ai_view)) return 0;

            char turn_sym = is_maximizing ? this->symbol : opponent_symbol;
            auto moves = sim_board.get_valid_moves(turn_sym);
            if (moves.empty()) return 0;

            if (is_maximizing) {
                int best = std::numeric_limits<int>::min();
                for (const auto& move : moves) {
                    sim_board.update_board(move);
                    best = std::max(best, minimax(sim_board, depth + 1, false));
                    sim_board.undo_move(move);
                }
                return best;
            }

            int best = std::numeric_limits<int>::max();
            for (const auto& move : moves) {
                sim_board.update_board(move);
                best = std::min(best, minimax(sim_board, depth + 1, true));
                sim_board.undo_move(move);
            }
            return best;
        }

    public:
        PyramidAIPlayer(std::string name, char symbol, char opponent)
            : Player<char>(std::move(name), symbol, PlayerType::AI),
              opponent_symbol(opponent) {
        }

        std::optional<Move<char>> choose_move() override {
            const Board<char>* base_ptr = this->get_board_ptr();
            const auto* pyr_ptr = dynamic_cast<const PyramidBoard*>(base_ptr);
            if (!pyr_ptr) return std::nullopt;

            auto cloned_unique = pyr_ptr->clone();
            auto* sim_ptr = dynamic_cast<PyramidBoard*>(cloned_unique.get());
            if (!sim_ptr) return std::nullopt;

            auto moves = sim_ptr->get_valid_moves(this->symbol);
            if (moves.empty()) return std::nullopt;

            int best_score = std::numeric_limits<int>::min();
            Move<char> best_move = moves.front();

            for (const auto& move : moves) {
                sim_ptr->update_board(move);
                int score = minimax(*sim_ptr, 1, false);
                sim_ptr->undo_move(move);

                if (score > best_score) {
                    best_score = score;
                    best_move = move;
                }
            }

            return best_move;
        }
    };
 

    PyramidConsoleUI::PyramidConsoleUI(int width)
        : ConsoleUI<char>(width) {
    }

    void PyramidConsoleUI::display_board_matrix(const std::vector<std::vector<char>>& matrix) const {
        if (matrix.empty() || matrix[0].empty()) return;

        int rows = static_cast<int>(matrix.size());
        int cols = static_cast<int>(matrix[0].size());

        std::cout << "\n   Pyramid Board (row col):\n";
        for (int i = 0; i < rows; ++i) {
            std::cout << "Row " << i << ": ";
            for (int j = 0; j < cols; ++j) {
                if (!PyramidBoard::is_pyramid_cell(i, j)) {
                    std::cout << std::string(cell_width + 3, ' ');
                } else {
                    char mark = (matrix[i][j] == ' ') ? '.' : matrix[i][j];
                    std::cout << "(" << i << "," << j << "):" << mark << " ";
                }
            }
            std::cout << "\n";
        }
        std::cout << std::endl;
    }

    std::array<std::shared_ptr<Player<char>>, 2> PyramidConsoleUI::setup_players() {
        constexpr std::array<char, 2> symbols = {'X', 'O'};
        std::array<std::shared_ptr<Player<char>>, 2> players;

        for (int i = 0; i < 2; ++i) {
            std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
            std::string name = prompt_player_name(label);
            PlayerType type = prompt_player_type(label);
            char opp = symbols[1 - i];

            if (type == PlayerType::RANDOM) {
                players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
            } else if (type == PlayerType::AI) {
                players[i] = std::make_shared<PyramidAIPlayer>(name, symbols[i], opp);
            } else {
                players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
            }
        }

        return players;
    }

    std::optional<Move<char>> PyramidConsoleUI::get_human_move(const Player<char>& player) {
        int x = -1;
        int y = -1;

        std::cout << player.get_name() << " (" << player.get_symbol()
                  << "), enter row and column (e.g., 0 2): ";
        if (!(std::cin >> x >> y)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return std::nullopt;
        }

        return Move<char>(x, y, player.get_symbol());
    }

} // namespace bgf
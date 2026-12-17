#include "fourbyfour.h"
#include <cstdlib>
#include <iostream>
#include <algorithm>
#include <limits>
#include <optional>
#include <string>
#include <utility>

using namespace std;
using namespace bgf;

FourByFourBoard::FourByFourBoard() : Board<char>(4, 4, BLANK) {
    board[0][0] = 'X'; board[0][1] = 'O'; board[0][2] = 'X'; board[0][3] = 'O';
    board[3][0] = 'O'; board[3][1] = 'X'; board[3][2] = 'O'; board[3][3] = 'X';
}

char FourByFourBoard::opponent_of(char symbol) {
    return (symbol == 'X') ? 'O' : 'X';
}

bool FourByFourBoard::is_adjacent(int x1, int y1, int x2, int y2) const {
    return abs(x1 - x2) + abs(y1 - y2) == 1;
}

bool FourByFourBoard::update_board(const Move<char>& move) {
    if (!move.has_origin()) return false;

    int from_x = move.get_origin()->first;
    int from_y = move.get_origin()->second;
    int to_x = move.get_x();
    int to_y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;
    if (board[from_y][from_x] != symbol) return false;
    if (board[to_y][to_x] != BLANK) return false;
    if (!is_adjacent(from_x, from_y, to_x, to_y)) return false;

    board[from_y][from_x] = BLANK;
    board[to_y][to_x] = symbol;
    n_moves++;
    return true;
}

bool FourByFourBoard::undo_move(const Move<char>& move) {
    if (!move.has_origin()) return false;

    int from_x = move.get_origin()->first;
    int from_y = move.get_origin()->second;
    int to_x = move.get_x();
    int to_y = move.get_y();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y)) return false;
    if (board[to_y][to_x] != move.get_symbol()) return false;

    board[to_y][to_x] = BLANK;
    board[from_y][from_x] = move.get_symbol();

    if (n_moves > 0) n_moves--;
    return true;
}

unique_ptr<Board<char>> FourByFourBoard::clone() const {
    return make_unique<FourByFourBoard>(*this);
}

vector<Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> valid_moves;
    const int dx[4] = { -1, 1, 0, 0 };
    const int dy[4] = { 0, 0, -1, 1 };

    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            if (board[x][y] != symbol) continue;

            for (int d = 0; d < 4; ++d) {
                int nx = x + dx[d];
                int ny = y + dy[d];
                if (in_bounds(nx, ny) && board[nx][ny] == BLANK) {
                    valid_moves.push_back(Move<char>(ny, nx, symbol, y, x));
                }
            }
        }
    }
    return valid_moves;
}

bool FourByFourBoard::has_three_in_a_row(char symbol) const {
    const int dx[4] = { 1, 0, 1, 1 };
    const int dy[4] = { 0, 1, 1, -1 };

    for (int x = 0; x < rows; ++x) {
        for (int y = 0; y < columns; ++y) {
            for (int d = 0; d < 4; ++d) {
                int count = 0;
                for (int step = 0; step < 3; ++step) {
                    int nx = x + dx[d] * step;
                    int ny = y + dy[d] * step;
                    if (in_bounds(nx, ny) && board[nx][ny] == symbol)
                        count++;
                }
                if (count == 3) return true;
            }
        }
    }
    return false;
}

bool FourByFourBoard::is_win(const Player<char>& player) const {
    return has_three_in_a_row(player.get_symbol());
}

bool FourByFourBoard::is_draw(const Player<char>& player) const {
    if (has_three_in_a_row(player.get_symbol())) return false;
    char opponent = opponent_of(player.get_symbol());
    return get_valid_moves(player.get_symbol()).empty() &&
           get_valid_moves(opponent).empty();
}

MinimaxPlayer::MinimaxPlayer(const string& name, char symbol, int depth)
    : Player<char>(name, symbol, PlayerType::AI), max_depth(depth) {
}

int MinimaxPlayer::minimax(FourByFourBoard& board, int depth, char current, char opp) {
    char me = symbol;
    char other = (me == 'X') ? 'O' : 'X';

    if (board.has_three_in_a_row(me)) return 100 + depth;
    if (board.has_three_in_a_row(other)) return -100 - depth;
    if (depth == 0) return 0;

    vector<Move<char>> moves = board.get_valid_moves(current);
    if (moves.empty()) return 0;

    bool maximizing = (current == me);
    int best = maximizing ? -1000 : 1000;

    for (const Move<char>& m : moves) {
        board.update_board(m);
        int score = minimax(board, depth - 1, opp, current);
        board.undo_move(m);

        best = maximizing ? max(best, score) : min(best, score);
    }
    return best;
}

optional<Move<char>> MinimaxPlayer::choose_move() {
    const Board<char>* real_board = get_board_ptr();
    if (!real_board) return nullopt;

    unique_ptr<Board<char>> copy = real_board->clone();
    FourByFourBoard* sim = dynamic_cast<FourByFourBoard*>(copy.get());
    if (!sim) return nullopt;

    char opp = (symbol == 'X') ? 'O' : 'X';
    vector<Move<char>> moves = sim->get_valid_moves(symbol);
    if (moves.empty()) return nullopt;

    int best_score = -100000;
    vector<Move<char>> best_moves;

    for (const Move<char>& m : moves) {
        sim->update_board(m);
        int score = minimax(*sim, max_depth - 1, opp, symbol);
        sim->undo_move(m);

        if (score > best_score) {
            best_score = score;
            best_moves.clear();
            best_moves.push_back(m);
        } else if (score == best_score) {
            best_moves.push_back(m);
        }
    }

    uniform_int_distribution<int> dist(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[dist(rng)];
}

FourByFourUI::FourByFourUI() : ConsoleUI<char>(3) {}

array<shared_ptr<Player<char>>, 2> FourByFourUI::setup_players() {
    array<shared_ptr<Player<char>>, 2> players;
    const char symbols[2] = { 'X', 'O' };
    const string labels[2] = { "Player 1 (X)", "Player 2 (O)" };

    for (int i = 0; i < 2; ++i) {
        string name = prompt_player_name(labels[i]);
        PlayerType type = prompt_player_type(labels[i]);

        if (type == PlayerType::RANDOM)
            players[i] = make_shared<RandomPlayer<char>>(name, symbols[i]);
        else if (type == PlayerType::AI)
            players[i] = make_shared<MinimaxPlayer>(name, symbols[i]);
        else
            players[i] = make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
    }
    return players;
}

optional<Move<char>> FourByFourUI::get_human_move(const Player<char>& player) {
    int fx, fy, tx, ty;
    cout << player.get_name() << " (" << player.get_symbol() << ")\n"
         << "Enter: from_row from_col to_row to_col  > ";

    if (!(cin >> fx >> fy >> tx >> ty)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return Move<char>(ty, tx, player.get_symbol(), fy, fx);
}

#ifdef STANDALONE
int main() {
    cout << "=== 4 x 4 Tic-Tac-Toe ===\n"
         << "Slide a token one step (up/down/left/right) to an empty square.\n"
         << "Get 3 in a row, column or diagonal to win!\n\n";

    auto ui = make_shared<FourByFourUI>();
    auto board = make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    GameEngine<char> game(board, players, ui);
    game.run();

    return 0;
}
#endif


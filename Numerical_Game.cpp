#include "Numerical_Game.h"
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <limits>

// ==================== NumericalBoard ====================

NumericalBoard::NumericalBoard()
    : Board<int>(3, 3, 0), movesCount(0), lastPlayer(0) {
    for (int n = 0; n < 10; ++n) used[n] = false;
}

// Player 1 = odd numbers, Player 2 = even numbers
int NumericalBoard::player_of(int number) {
    return (number % 2 == 1) ? 1 : 2;
}

// True if any complete row/column/diagonal sums to 15
bool NumericalBoard::has_line_15() const {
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

bool NumericalBoard::update_board(const Move<int>& move) {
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

bool NumericalBoard::undo_move(const Move<int>& move) {
    int r = move.get_x();
    int c = move.get_y();
    int number = move.get_symbol();

    if (!in_bounds(r, c) || board[r][c] != number || number < 1 || number > 9) return false;

    board[r][c] = 0;
    used[number] = false;
    --movesCount;
    n_moves = movesCount;
    // Turns alternate, so the last mover is now the other player
    lastPlayer = (movesCount == 0) ? 0 : (player_of(number) == 1 ? 2 : 1);
    return true;
}

// Only the player who just moved can win
bool NumericalBoard::is_win(int player) const {
    return lastPlayer == player && has_line_15();
}
bool NumericalBoard::is_win(const Player<int>& player) const {
    return is_win(player.get_symbol());
}

bool NumericalBoard::is_lose(const Player<int>& player) const {
    return is_win(player.get_symbol() == 1 ? 2 : 1);
}

bool NumericalBoard::is_draw(int) const {
    return movesCount == 9 && !has_line_15();
}
bool NumericalBoard::is_draw(const Player<int>& player) const {
    return is_draw(player.get_symbol());
}

unique_ptr<Board<int>> NumericalBoard::clone() const {
    return make_unique<NumericalBoard>(*this);
}

// Every unused number of this player, in every empty cell
vector<Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    vector<Move<int>> moves;
    if (symbol != 1 && symbol != 2) return moves;

    for (int n = symbol; n <= 9; n += 2) {
        if (used[n]) continue;
        for (int r = 0; r < rows; ++r)
            for (int c = 0; c < columns; ++c)
                if (board[r][c] == 0) moves.emplace_back(r, c, n);
    }
    return moves;
}

// ==================== NumericalMinimaxPlayer ====================

NumericalMinimaxPlayer::NumericalMinimaxPlayer(string name, int symbol)
    : Player<int>(move(name), symbol, PlayerType::AI) {
}

// Looks a few moves ahead. Win = positive, loss = negative, anything else = 0
int NumericalMinimaxPlayer::minimax(NumericalBoard& board, int depth, bool my_turn) const {
    int other = (symbol == 1) ? 2 : 1;

    // A faster win (more depth left) is better
    if (board.is_win(symbol)) return 100 + depth;
    if (board.is_win(other)) return -100 - depth;
    if (depth == 0 || board.is_draw(symbol)) return 0;

    int best = my_turn ? -1000 : 1000;

    for (const auto& move : board.get_valid_moves(my_turn ? symbol : other)) {
        board.update_board(move);
        int value = minimax(board, depth - 1, !my_turn);
        board.undo_move(move);

        if (my_turn ? value > best : value < best) best = value;
    }
    return best;
}

optional<Move<int>> NumericalMinimaxPlayer::choose_move() {
    // Work on a copy so the real board never changes
    NumericalBoard copy = *static_cast<const NumericalBoard*>(boardPtr);

    optional<Move<int>> best_move;
    int best = -1000;

    for (const auto& move : copy.get_valid_moves(symbol)) {
        copy.update_board(move);
        int value = minimax(copy, 3, false);   // look 4 moves ahead in total
        copy.undo_move(move);

        if (value > best) {
            best = value;
            best_move = move;
        }
    }
    return best_move;
}

// ==================== NumericalUI ====================

NumericalUI::NumericalUI()
    : ConsoleUI<int>(3) {
}

void NumericalUI::display_board_matrix(const vector<vector<int>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;
    int rows = static_cast<int>(matrix.size());
    int columns = static_cast<int>(matrix[0].size());

    cout << "\n    ";
    for (int j = 0; j < columns; ++j)
        cout << setw(cell_width) << j << "  ";
    cout << "\n   " << string((cell_width + 2) * columns, '-') << "\n";

    for (int i = 0; i < rows; ++i) {
        cout << setw(2) << i << " |";
        for (int j = 0; j < columns; ++j) {
            if (matrix[i][j] == 0)
                cout << setw(cell_width) << ' ' << " |";
            else
                cout << setw(cell_width) << matrix[i][j] << " |";
        }
        cout << "\n   " << string((cell_width + 2) * columns, '-') << "\n";
    }
    cout << endl;
}

array<shared_ptr<Player<int>>, 2> NumericalUI::setup_players() {
    auto create_player = [this](const string& label, int symbol) -> shared_ptr<Player<int>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        if (type == PlayerType::RANDOM)
            return make_shared<RandomPlayer<int>>(name, symbol);
        if (type == PlayerType::AI)
            return make_shared<NumericalMinimaxPlayer>(name, symbol);
        return make_shared<Player<int>>(name, symbol, PlayerType::HUMAN);
    };

    // symbol 1 = odd numbers, symbol 2 = even numbers
    auto first = create_player("Player 1 (odd)", 1);
    auto second = create_player("Player 2 (even)", 2);
    return { first, second };
}

optional<Move<int>> NumericalUI::get_human_move(const Player<int>& player) {
    bool odd = (player.get_symbol() == 1);
    cout << "\n" << player.get_name() << ", you can use: "
              << (odd ? "1, 3, 5, 7, 9" : "2, 4, 6, 8") << "\n"
              << "Enter row (0-2), column (0-2) and number: ";

    int x, y, num;
    while (!(cin >> x >> y >> num) || x < 0 || x > 2 || y < 0 || y > 2
           || num < 1 || num > 9 || (num % 2 == 1) != odd) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Try again: ";
    }
    return Move<int>(x, y, num);
}

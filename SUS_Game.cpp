#include "SUS_Game.h"

// ==================== SUSBoard ====================

int SUSBoard::count_sus() const {
    auto sus = [this](int a, int b, int c) {   // cells are numbered 0 to 8
        return board[a / 3][a % 3] == 'S' && board[b / 3][b % 3] == 'U' && board[c / 3][c % 3] == 'S';
    };

    int count = sus(0, 4, 8) + sus(2, 4, 6);                        // diagonals
    for (int i = 0; i < 3; ++i)
        count += sus(3 * i, 3 * i + 1, 3 * i + 2) + sus(i, i + 3, i + 6);  // row and column
    return count;
}

bool SUSBoard::update_board(const Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char symbol = move.get_symbol();
    if (symbol != 'S' && symbol != 'U') return false;
    if (!in_bounds(x, y) || board[x][y] != ' ') return false;

    int before = count_sus();
    board[x][y] = symbol;
    ++n_moves;

    // New lines = points of the player who made this move
    (symbol == 'S' ? s_score : u_score) += count_sus() - before;
    return true;
}

bool SUSBoard::undo_move(const Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char symbol = move.get_symbol();
    if (!in_bounds(x, y) || board[x][y] != symbol) return false;

    int before = count_sus();
    board[x][y] = ' ';
    --n_moves;
    (symbol == 'S' ? s_score : u_score) -= before - count_sus();
    return true;
}

bool SUSBoard::is_win(const Player<char>& player) const {
    return is_full() && score_diff(player.get_symbol()) > 0;
}

bool SUSBoard::is_lose(const Player<char>& player) const {
    return is_full() && score_diff(player.get_symbol()) < 0;
}

bool SUSBoard::is_draw(const Player<char>& player) const {
    return is_full() && score_diff(player.get_symbol()) == 0;
}

vector<Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == ' ') moves.emplace_back(i, j, symbol);
    return moves;
}

// ==================== SUSMinimaxPlayer ====================

// Best final result for the AI, assuming both players play perfectly
int SUSMinimaxPlayer::minimax(SUSBoard& board, char turn) const {
    if (board.is_full()) return board.score_diff(symbol);

    bool my_turn = (turn == symbol);
    int best = my_turn ? -100 : 100;

    for (const auto& move : board.get_valid_moves(turn)) {
        board.update_board(move);
        int value = minimax(board, turn == 'S' ? 'U' : 'S');
        board.undo_move(move);

        if (my_turn ? value > best : value < best) best = value;
    }
    return best;
}

optional<Move<char>> SUSMinimaxPlayer::choose_move() {
    // Work on a copy so the real board never changes
    SUSBoard copy = *static_cast<const SUSBoard*>(boardPtr);

    optional<Move<char>> best_move;
    int best = -100;

    for (const auto& move : copy.get_valid_moves(symbol)) {
        copy.update_board(move);
        int value = minimax(copy, symbol == 'S' ? 'U' : 'S');
        copy.undo_move(move);

        if (value > best) {
            best = value;
            best_move = move;
        }
    }
    return best_move;
}

// ==================== SUSConsoleUI ====================

void SUSConsoleUI::display_board_matrix(const vector<vector<char>>& matrix) const {
    ConsoleUI<char>::display_board_matrix(matrix);
    cout << "Score  S: " << board.get_score('S') << "   U: " << board.get_score('U') << "\n";
}

array<shared_ptr<Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create = [this](char symbol) -> shared_ptr<Player<char>> {
        string label = string("Player ") + symbol;
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        if (type == PlayerType::RANDOM) return make_shared<RandomPlayer<char>>(name, symbol);
        if (type == PlayerType::AI) return make_shared<SUSMinimaxPlayer>(name, symbol);
        return make_shared<Player<char>>(name, symbol, type);
    };

    auto first = create('S');
    auto second = create('U');
    return { first, second };
}

optional<Move<char>> SUSConsoleUI::get_human_move(const Player<char>& player) {
    int x, y;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter row and column (0 to 2): ";

    while (!(cin >> x >> y)) {          // letters instead of numbers
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter two numbers: ";
    }
    // Out of range or taken cells are rejected by update_board
    return Move<char>(x, y, player.get_symbol());
}

#include "FourInARow.h"

// ==================== FourBoard ====================

int FourBoard::lowest_row(int col) const {
    for (int row = 5; row >= 0; --row)
        if (in_bounds(row, col) && board[row][col] == ' ') return row;
    return -1;
}

bool FourBoard::update_board(const Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    // Only the lowest empty square of the column is allowed
    if (!in_bounds(x, y) || x != lowest_row(y)) return false;

    board[x][y] = move.get_symbol();
    ++n_moves;
    return true;
}

bool FourBoard::undo_move(const Move<char>& move) {
    board[move.get_x()][move.get_y()] = ' ';
    --n_moves;
    return true;
}

bool FourBoard::is_win(const Player<char>& player) const {
    const int dirs[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };   // right, down, diagonals

    for (int r = 0; r < 6; ++r)
        for (int c = 0; c < 7; ++c)
            for (auto& d : dirs) {
                int k = 0;   // how many of my marks in a row from (r, c)
                while (k < 4 && in_bounds(r + k * d[0], c + k * d[1]) &&
                       board[r + k * d[0]][c + k * d[1]] == player.get_symbol()) ++k;
                if (k == 4) return true;
            }
    return false;
}

bool FourBoard::is_draw(const Player<char>& player) const {
    return n_moves == 42 && !is_win(player);
}

vector<Move<char>> FourBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int col : { 3, 2, 4, 1, 5, 0, 6 }) {   // middle columns are stronger
        int row = lowest_row(col);
        if (row != -1) moves.emplace_back(row, col, symbol);
    }
    return moves;
}

unique_ptr<Board<char>> FourBoard::clone() const {
    return make_unique<FourBoard>(*this);
}

// ==================== FourAIPlayer ====================

int FourAIPlayer::minimax(FourBoard& board, int depth, bool my_turn) const {
    char other = (symbol == 'X') ? 'O' : 'X';
    Player<char> opponent("", other, PlayerType::HUMAN);

    // Win = positive, loss = negative (a faster win is better)
    if (board.is_win(*this)) return 10000 + depth;
    if (board.is_win(opponent)) return -10000 - depth;
    if (depth == 0 || board.is_draw(*this)) return 0;

    int best = my_turn ? -100000 : 100000;

    for (const auto& move : board.get_valid_moves(my_turn ? symbol : other)) {
        board.update_board(move);
        int value = minimax(board, depth - 1, !my_turn);
        board.undo_move(move);

        if (my_turn ? value > best : value < best) best = value;
    }
    return best;
}

optional<Move<char>> FourAIPlayer::choose_move() {
    // Work on a copy so the real board never changes
    if (!boardPtr) return nullopt;

    unique_ptr<Board<char>> cloned = boardPtr->clone();
    // clone() returns a Board<char>, but minimax needs a FourBoard
    FourBoard* sim = dynamic_cast<FourBoard*>(cloned.get());
    if (!sim) return nullopt;
    FourBoard& copy = *sim;

    optional<Move<char>> best_move;
    int best = -100000;

    for (const auto& move : copy.get_valid_moves(symbol)) {
        copy.update_board(move);
        int value = minimax(copy, 4, false);   // look 5 moves ahead in total
        copy.undo_move(move);

        if (value > best) {
            best = value;
            best_move = move;
        }
    }
    return best_move;
}

// ==================== FourConsoleUI ====================

array<shared_ptr<Player<char>>, 2> FourConsoleUI::setup_players() {
    auto create = [this](char symbol) -> shared_ptr<Player<char>> {
        string label = string("Player ") + symbol;
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        if (type == PlayerType::RANDOM) return make_shared<RandomPlayer<char>>(name, symbol);
        if (type == PlayerType::AI) return make_shared<FourAIPlayer>(name, symbol);
        return make_shared<Player<char>>(name, symbol, type);
    };

    auto first = create('X');
    auto second = create('O');
    return { first, second };
}

optional<Move<char>> FourConsoleUI::get_human_move(const Player<char>& player) {
    int col;
    cout << player.get_name() << " (" << player.get_symbol() << "), enter column (0 to 6): ";

    while (!(cin >> col)) {          // letters instead of a number
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please enter a number: ";
    }

    // The row is found automatically. A full or wrong column is rejected by update_board
    auto board = static_cast<const FourBoard*>(player.get_board_ptr());
    return Move<char>(board->lowest_row(col), col, player.get_symbol());
}

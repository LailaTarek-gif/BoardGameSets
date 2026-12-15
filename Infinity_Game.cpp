#include "Infinity_Game.h"
#include <cstdlib>
#include <iostream>
#include <limits>

// ==================== InfinityBoard ====================

// True if this symbol has three in a row, column or diagonal
bool InfinityBoard::has_line(char s) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
    }
    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) ||
           (board[0][2] == s && board[1][1] == s && board[2][0] == s);
}

bool InfinityBoard::update_board(const Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char s = move.get_symbol();

    if (winner != ' ' || !in_bounds(x, y) || board[x][y] != ' ') return false;
    if (s != 'X' && s != 'O') return false;

    board[x][y] = s;
    history.push_back({ x, y });
    ++n_moves;

    if (has_line(s)) {
        winner = s;
    }
    else if (n_moves >= 7) {
        // The oldest mark disappears
        board[history.front().first][history.front().second] = ' ';
        history.pop_front();
    }
    return true;
}

bool InfinityBoard::is_win(const Player<char>& player) const {
    return winner == player.get_symbol();
}

// The game has no draw, it just keeps going
bool InfinityBoard::is_draw(const Player<char>&) const {
    return false;
}

vector<Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    if (winner != ' ') return moves;

    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == ' ') moves.emplace_back(i, j, symbol);
    return moves;
}

// ==================== InfinityMinimaxPlayer ====================

// Marks disappear, so instead of undo we try each move on a new copy of the board
int InfinityMinimaxPlayer::minimax(const InfinityBoard& board, int depth, bool my_turn) const {
    char other = (symbol == 'X') ? 'O' : 'X';

    // A faster win (more depth left) is better
    if (board.get_winner() == symbol) return 100 + depth;
    if (board.get_winner() == other) return -100 - depth;
    if (depth == 0) return 0;

    int best = my_turn ? -1000 : 1000;

    for (const auto& move : board.get_valid_moves(my_turn ? symbol : other)) {
        InfinityBoard next = board;
        next.update_board(move);
        int value = minimax(next, depth - 1, !my_turn);

        if (my_turn ? value > best : value < best) best = value;
    }
    return best;
}

optional<Move<char>> InfinityMinimaxPlayer::choose_move() {
    const InfinityBoard& real = *static_cast<const InfinityBoard*>(boardPtr);

    optional<Move<char>> best_move;
    int best = -1000;

    for (const auto& move : real.get_valid_moves(symbol)) {
        InfinityBoard next = real;
        next.update_board(move);
        int value = minimax(next, 5, false);   // look 6 moves ahead in total

        if (value > best) {
            best = value;
            best_move = move;
        }
    }
    return best_move;
}

// ==================== InfinityUI ====================

InfinityUI::InfinityUI()
    : ConsoleUI<char>(3) {
}

array<shared_ptr<Player<char>>, 2> InfinityUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<Player<char>> {
        string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);

        if (type == PlayerType::RANDOM)
            return make_shared<RandomPlayer<char>>(name, symbol);
        if (type == PlayerType::AI)
            return make_shared<InfinityMinimaxPlayer>(name, symbol);
        return make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
    };

    auto first = create_player("Player X", 'X');
    auto second = create_player("Player O", 'O');
    return { first, second };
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

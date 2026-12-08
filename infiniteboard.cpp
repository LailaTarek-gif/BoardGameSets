#include "BoardGame_FrameWork.h"
#include <iostream>
#include <deque>
#include <utility>
#include <vector>
using namespace std;

class InfinityBoard : public Board {
private:
    int grid[3][3];
    deque<pair<int, int>> history;
    int totalMove;
    int nextPlayer;
    int winner;

    bool has_line(int p) const {
        for (int i = 0; i < 3; ++i) {
            if (grid[i][0] == p && grid[i][1] == p && grid[i][2] == p)
                return true;
            if (grid[0][i] == p && grid[1][i] == p && grid[2][i] == p)
                return true;
        }
        if (grid[0][0] == p && grid[1][1] == p && grid[2][2] == p)
            return true;
        if (grid[0][2] == p && grid[1][1] == p && grid[2][0] == p)
            return true;
        return false;
    }

public:
    InfinityBoard() {
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                grid[r][c] = 0;
        totalMove = 0;
        nextPlayer = 1;
        winner = 0;
    }

    bool update_board(const Move& move) override {
        int r = move.get_x();
        int c = move.get_y();
        int p = move.get_symbol();

        if (winner != 0) return false;
        if (r < 0 || r > 2 || c < 0 || c > 2) return false;
        if (p != 1 && p != 2) return false;
        if (grid[r][c] != 0) return false;

        grid[r][c] = p;
        history.push_back(make_pair(r, c));
        totalMove++;

        if (has_line(p)) {
            winner = p;
        } else if (totalMove >= 7) {
            pair<int, int> oldest = history.front();
            history.pop_front();
            grid[oldest.first][oldest.second] = 0;
        }

        nextPlayer = (p == 1) ? 2 : 1;
        return true;
    }

    bool is_win(int player) const override {
        return winner == player;
    }

    bool is_lose(int player) const override {
        return winner != 0 && winner != player;
    }

    bool is_draw(int player) const override {
        (void)player;
        return false;   // the game never ends in a draw
    }

    vector<Move> get_valid_moves(int player) const override {
        vector<Move> moves;
        if (winner != 0 || player != nextPlayer) return moves;
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                if (grid[r][c] == 0)
                    moves.push_back(Move(r, c, player));
        return moves;
    }

    vector<vector<int>> get_display_matrix() const override {
        vector<vector<int>> matrix(3, vector<int>(3, 0));
        for (int r = 0; r < 3; r++)
            for (int c = 0; c < 3; c++)
                matrix[r][c] = grid[r][c];
        return matrix;
    }

    int get_next_player() const { return nextPlayer; }
};

void print_matrix(const vector<vector<int>>& m) {
    cout << "    0  1  2\n";
    for (int r = 0; r < 3; r++) {
        cout << r << "   ";
        for (int c = 0; c < 3; c++) {
            if (m[r][c] == 0) cout << ".  ";
            else cout << (m[r][c] == 1 ? 'x' : 'o') << "  ";
        }
        cout << "\n";
    }
    cout << endl;
}

void try_move(Board* board, int row, int col, int player) {
    bool ok = board->update_board(Move(row, col, player));
    cout << "Player " << player << " at (" << row << "," << col << "): "
         << (ok ? "accepted" : "REJECTED") << endl;
}

int main() {
    Board* board = new InfinityBoard();

    cout << "--- Test 1: oldest mark vanishes on the 7th move ---\n";
    try_move(board, 0, 0, 1);
    try_move(board, 1, 0, 2);
    try_move(board, 0, 1, 1);
    try_move(board, 1, 1, 2);
    try_move(board, 2, 2, 1);
    try_move(board, 2, 0, 2);
    print_matrix(board->get_display_matrix());
    try_move(board, 2, 1, 1);
    print_matrix(board->get_display_matrix());
    cout << "Draw? " << (board->is_draw(1) ? "yes" : "no") << endl;
    cout << "Valid places for player 2: " << board->get_valid_moves(2).size() << endl;
    cout << "Valid places for player 1 (not his turn): "
         << board->get_valid_moves(1).size() << endl;
    delete board;

    cout << "\n--- Test 2: a win ---\n";
    board = new InfinityBoard();
    try_move(board, 0, 0, 1);
    try_move(board, 1, 0, 2);
    try_move(board, 0, 1, 1);
    try_move(board, 1, 1, 2);
    try_move(board, 0, 2, 1);
    print_matrix(board->get_display_matrix());
    cout << "Player 1 win?  " << (board->is_win(1) ? "yes" : "no") << endl;
    cout << "Player 2 loses? " << (board->is_lose(2) ? "yes" : "no") << endl;
    cout << "Draw?          " << (board->is_draw(1) ? "yes" : "no") << endl;
    try_move(board, 2, 2, 2);   // rejected: game already won
    delete board;

    cout << "\n--- Test 3: invalid moves ---\n";
    board = new InfinityBoard();
    try_move(board, 1, 1, 2);
    try_move(board, 1, 1, 1);   // rejected: cell occupied
    try_move(board, 1, 1, 2);   // rejected: cell occupied
    try_move(board, 3, 0, 2);   // rejected: out of bounds
    delete board;

    return 0;
}


    
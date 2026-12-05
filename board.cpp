#include <iostream>
#include <vector>
#include "BoardGame_Framework.h"
using namespace std;

class Move {
private:
	int x;
	int y;
	int symbol;
	bool has_origin;
	int origin_x;
	int origin_y;


public:
	Move(int row, int col, int number) {
		x = row;
		y = col;
		symbol = number;
		has_origin = false;
		origin_x = -1;
		origin_y = -1;
	}


	Move(int row, int col, int number, int fromRow, int fromCol) {
		x = row;
		y = col;
		symbol = number;
		has_origin = true;
		origin_x = fromRow;
		origin_y = fromCol;
	}
	int get_x() const { return x; }
	int get_y() const { return y; }
	int get_symbol() const { return symbol; }
	bool get_has_origin() const { return has_origin; }
	int get_origin_x() const { return origin_x; }
	int get_origin_y() const { return origin_y; }


	class Board {
	public:
		virtual ~Board() {}

		virtual bool update_board(const Move& move) = 0;
		virtual bool is_win(int player) const = 0;
		virtual bool is_draw(int player) const = 0;

		bool is_lose(int player) const {
			int other = (player == 1) ? 2 : 1;
			return is_win(other);


			virtual vector<Move> get_valid_moves(int player) const = 0;
			virtual vector<vector<int>> get_display_matrix() const = 0;
		};


		class NumberBoard : public Board {
		private:
			int grid[3][3];
			bool used[10];
			int movesCount;
			int lastPlayer;

			int player_of(int number) const {
				if (number % 2 == 1) return 1;
				return 2;
			}

			bool line_is_15(int a, int b, int c) const {
				if (a == 0 || b == 0 || c == 0) return false;
				return (a + b + c) == 15;
			}

			bool has_winning_line(int player) const {
				int target_sum = 15;
				for (int i = 0; i < 3; ++i) {
					if (line_is_15(grid[i][0], grid[i][1], grid[i][2]) && player_of(grid[i][0]) == player) return true;
					if (line_is_15(grid[0][i], grid[1][i], grid[2][i]) && player_of(grid[0][i]) == player) return true;
				}
				if (line_is_15(grid[0][0], grid[1][1], grid[2][2]) && player_of(grid[0][0]) == player) return true;
				if (line_is_15(grid[0][2], grid[1][1], grid[2][0]) && player_of(grid[0][2]) == player) return true;
				return false;
			}

		public:
			NumericalBoard() {
				for (int r = 0; r < 3; r++) {
					for (int c = 0; c < 3; c++) {
						grid[r][c] = 0;
					}
				}
				for (int n = 1; n <= 10; n++) {
					used[n] = false;
				}
				movesCount = 0;
				lastPlayer = 0;
			}


			bool update_board(const Move& move) override {
				int r = move.get_x();
				int c = move.get_y();
				int n = move.get_symbol();

				if (r < 0 || r > 2 || c < 0 || c > 2) return false;
				if (n < 1 || n > 9) return false;
				if (grid[r][c] != 0) return false;
				if (used[n]) return false;

				grid[r][c] = n;
				used[n] = true;
				movesCount++;
				lastPlayer = player_of(n);
				return true;
			}

			bool is_win(int player) const override {
				return (lastPlayer == player) && has_line_of_15();
			}

			bool is_draw(int player) const override {
				(void)player;
				return movesCount == 9 && !has_line_of_15();
			}

			bool is_lose(int player) const override {
				int otherPlayer = (player == 1) ? 2 : 1;
				return (lastPlayer == otherPlayer) && has_line_of_15();
			}

			vector<Move> get_valid_moves(int symbol) const override {
				vector<Move> noves;
				if (symbol < 1 || symbol > 9 || used[symbol]) return moves;

				for (int r = 0; r < 3; r++) {
					for (int c = 0; c < 3; c++) {
						if (grid[r][c] == 0) {
							moves.push_back(Move(r, c, symbol));
						}
					}
				}
				return moves;
			}

			vector<vector<int>> get_display_matrix() const override {
				vector<vector<int>> matrix(3, vector<int>(3, 0));
				for (int r = 0; r < 3; r++) {
					for (int c = 0; c < 3; c++) {
						matrix[r][c] = grid[r][c];
					}
				}
				return matrix;
			}

		};

		void print_matrix(const vector<vector<int>>& matrix) {
			cout << " 0   1  2\n";
			for (int r = 0; r < 3; r++) {
				cout << r << "   ";
				for (int c = 0; c < 3; c++) {
					if (m[r][c] == 0) cout << ".   ";
					else cout << m[r][c] << "   ";
				}
				cout << "\n";
			}
			cout << endl;
		}

		void try_move(Board* board, int row, int col, int number) {
			bool ok = board->update_board((row, col, number));
			cout << "place " number << "at (" << row << "," << col << "):"
				<< (ok ? "accpted" : "REJECTED") << endl;
		}


		int main() {
			Board* board = new NumericalBoard();

			cout << "--- Test 1: a win ---\n";
			try_move(board, 1, 1, 5);
			try_move(board, 0, 0, 4);
			try_move(board, 1, 1, 8);
			try_move(board, 0, 2, 5);
			try_move(board, 2, 2, 6);

			print_matrix(board->get_matrix());

			cout << "Player 2 win? " << (board->is_win(2) ? "yes" : "no") << endl;
			cout << "Player 1 loses?" << (board->is_lose(1) ? "yes" : "no" << endl;
			cout << "Draw?          " << (board->is_draw(1) ? "yes" : "no") << endl;


			cout << "\n Valid places for number 3: " << board->get_valid_moves(3).size() << endl;
			cout << "valid places for number 5 (used): " << board->get_valid_(5).size() << endl;
			delete board;

			cout << "\n-- - test 2: a draw ---\n";
			board = new NumeriaclBoard();
			try_move(board, 0, 0, 1);
			try_move(board, 0, 1, 2);
			try_move(board, 0, 2, 3);
			try_move(board, 1, 0, 4);
			try_move(board, 1, 1, 5);
			try_move(board, 1, 2, 7);
			try_move(board, 2, 0, 6);
			try_move(board, 2, 1, 9);
			try_move(board, 2, 2, 8);
			print_matrix(board->get_matrix());
			cout << "Draw? " << (board->is_draw(1) ? "yes" : "no") << endl;
			delete board;

			return 0;

		}
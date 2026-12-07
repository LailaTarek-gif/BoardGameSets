#ifndef BoardGame_Framework_h
#define BoardGame_Framework_h

#include <vector>
#include "Num_Move.h"
#include "BoardGame_Framework.h"

class Board {
private:
    int x;
    int y;
    int symbol;
    bool has_origin;
    int origin_x;
    int origin_y;

public:
   Move (int row, int col, int number) {
        x = row;
        y = col;
        symbol = number;
        has_origin = false;
        origin_x = -1;
        origin_y = -1;

        Move(int row, int col, int number, int fromRow, int fromCol) {
            x = row;
            y = col;
            symbol = number;
            has_origin = true;
            origin_x = fromRow;
            origin_y = fromCol;

            int get_x() const { return x; }
            int get_y() const { return y; }
            int get_symbol() const { return symbol; }
            bool get_has_origin() const { return has_origin; }
            int get_origin_x() const { return origin_x; }
            int get_origin_y() const { return origin_y; }

    }


        class board {
            public:
                virtual ~Board() {}
                virtual bool update_board(const Move& move) = 0;
                virtual bool is_win(int player) const = 0;
                virtual bool is_draw(int player) const = 0;
                bool is_lose(int player) const {
                    int other = (player == 1) ? 2 : 1;
                    return is_win(other);
                }
                virtual std::vector<Move> get_valid_moves(int player) const = 0;
                virtual std::vector<std::vector<int>> get_display_matrix() const = 0;


};

#endif // BOARD_H
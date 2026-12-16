#include "BoardGame_frameWork.h"
#include <memory>
#include <vector>

namespace bgf {

    class MemoryTicTacToeBoard : public Board<char> {
    private:
        char blank_char;
        char hidden_char;

        bool has_three_in_a_row(char symbol) const;

    public:
        explicit MemoryTicTacToeBoard(char blank = ' ', char hidden = '?');

        bool update_board(const Move<char>& move) override;
        bool is_win(const Player<char>& player) const override;
        bool is_draw(const Player<char>& player) const override;
        bool undo_move(const Move<char>& move) override;
        std::unique_ptr<Board<char>> clone() const override;
        std::vector<Move<char>> get_valid_moves(char symbol) const override;
        std::vector<std::vector<char>> get_display_matrix() const override;
    };

} // namespace bgf
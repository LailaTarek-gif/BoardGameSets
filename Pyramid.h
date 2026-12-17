#pragma once
#include "BoardGame_Framework.h"
namespace bgf {


class PyramidBoard : public Board<char> {
private:
    char blank_symbol;

    bool has_three_in_a_row(char symbol) const;
    public: 
       explicit PyramidBoard(char blank =' ');

       static bool is_pyramid_cell(int x, int y);


       bool update_board(const Move<char>& move) override;
       bool undo_move(const Move<char>& move) override;
       bool is_win(const Player<char>& player) const override;
       bool is_draw(const Player<char>& player) const override;
       bool game_is_over(const Player<char>& player) const override;

       std::unique_ptr<Board<char>> clone() const override;
       std::vector<Move<char>> get_valid_moves(char symbol) const override;
};

class PyramidAIPlayer : public Player<char>{
    private:
    char opponent_symbol;

    int minimax(PyramidBoard& sim_board, int depth, bool is_maximizing) const;

   public:
        ~PyramidAIPlayer() override = default;

        PyramidAIPlayer(std::string name, char symbol, char opponent);

        std::optional<Move<char>> choose_move() override;
    };

class PyramidConsoleUI : public ConsoleUI<char> {
    public:
    explicit PyramidConsoleUI(int width = 3);

    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override;
    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
    };

} // namespace bgf

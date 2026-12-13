
#include "BoardGame_Framework.h"

#include <array>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>
#include <utility>
using namespace std;

class FourByFourBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';

    bool is_adjacent(int x1, int y1, int x2, int y2) const;
    static char opponent_of(char symbol);

public:
    FourByFourBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win (const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    bool undo_move(const bgf::Move<char>& move) override;
    unique_ptr<bgf::Board<char>> clone() const override;
    vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    bool has_three_in_a_row(char symbol) const;
};

class MinimaxPlayer : public bgf::Player<char> {
private:
    int max_depth;
    mt19937 rng{ random_device{}() };

    int minimax(FourByFourBoard& board, int depth, char current, char opp);

public:
    MinimaxPlayer(const string& name, char symbol, int depth = 4);
    optional<bgf::Move<char>> choose_move() override;
};

class FourByFourUI : public bgf::ConsoleUI<char> {
public:
    FourByFourUI();

    array<shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

       

















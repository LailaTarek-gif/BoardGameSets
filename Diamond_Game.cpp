//Game #6 Diamond Tic Tac Toe - A 5x5 grid arranged in a diamond shape 
// win by completing a line of 3 & a line of 4, in 2 different directions but can share one mark in common 

#include "Diamond_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// DiamondBoard 

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(7, 7, BLANK) {
        for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (!is_valid_cell(r, c)) {
                board[r][c] = BLOCKED;
            }
        }
    }
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

std::vector<std::vector<char>> DiamondBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display = board;


    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (!is_valid_cell(r, c)) {
                display[r][c] = BLOCKED;
            }
        }
    }
    return display;
}

//check for valid cells and line lengths

bool DiamondBoard::is_valid_cell(int r, int c) const {
   return in_bounds(r,c)  &&  (std::abs(r - 3) + std::abs(c - 3) <= 3) ;
}

void DiamondBoard::collect_lines(char sym, int len, std::vector<Line>& out) const {

    // dir: 0 = horizontal (0,1), 1 = vertical (1,0), 2 = diagonal1 (1,1), 3 = diagonal2 (1,-1)
    static constexpr int dr[4] = {0, 1, 1,  1};
    static constexpr int dc[4] = {1, 0, 1, -1};

    out.clear();

    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            for (int d = 0; d < 4; ++d) {
                Line line;
                line.dir = d;
                bool ok = true;

                for (int k = 0; k < len; ++k) {
                    int nr = r + k * dr[d];
                    int nc = c + k * dc[d];
                    if (!is_valid_cell(nr, nc) || board[nr][nc] != sym) {
                        ok = false;
                        break;
                    }
                    line.cells[nr][nc] = true;
                }

                if (ok) {
                    out.push_back(line);
                }
                }
                }
                }
}

bool DiamondBoard::share_a_cell(const Line& a, const Line& b) const {
    for (int r = 0; r < 7; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (a.cells[r][c] && b.cells[r][c]) {
                return true;
            }
        }
    }
    return false;
}

// win and draw

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();
    std::vector<Line> threes;
    std::vector<Line> fours;

    collect_lines(sym, 3, threes);
    collect_lines(sym, 4, fours);

    for (const auto& l3 : threes) {
        for (const auto& l4 : fours) {
            if (l3.dir != l4.dir && share_a_cell(l3, l4)) {
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 25 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this);
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(25 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}


// DiamondConsoleUI

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        /*case bgf::PlayerType::AI:
            return std::make_shared<XOMinimaxPlayer>(name, symbol); */
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
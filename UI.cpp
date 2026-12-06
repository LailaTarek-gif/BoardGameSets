#pragma once
#include <iostream>
#include <iomanip>
#include "BoardGame_Framework.h"
using namespace std;
using namespace bgf;

class NumericalUI : public ConsoleUI<int> {
public:
    void display_board_matrix(const vector<vector<int>>& matrix) const override {
        if (matrix.empty() || matrix[0].empty()) return;

        int rows = matrix.size();
        int columns = matrix[0].size();

        // 1) Columns
        cout << "\n    ";
        for (int j = 0; j < columns; j++)
            cout << setw(cell_width + 1) << j;

        // 2) First horizontal line
        cout << "\n   " << string((cell_width + 2) * columns, '-') << "\n";

        // 3) Rows
        for (int i = 0; i < rows; i++) {
            cout << setw(2) << i << " |";                      

            for (int j = 0; j < columns; j++) {               
                if (matrix[i][j] == 0)
                    cout << setw(cell_width) << ' ' << " |";
                else
                    cout << setw(cell_width) << matrix[i][j] << " |";
            }

            cout << "\n   " << string((cell_width + 2) * columns, '-') << "\n";
        }
        cout << endl;
    }

    array<shared_ptr<Player<int>>, 2> setup_players() override {
        array<shared_ptr<Player<int>>, 2> players;

        for (int i = 0; i < 2; i++) {
            int symbol = i + 1;                                // 1 = odd, 2 = even
            string label = "Player " + to_string(symbol);
            string name = prompt_player_name(label);
            PlayerType type = prompt_player_type(label);

            if (type == PlayerType::HUMAN)
                players[i] = make_shared<Player<int>>(name, symbol, PlayerType::HUMAN);
            else
                players[i] = make_shared<RandomPlayer<int>>(name, symbol);
        }
        return players;
    }

    optional<Move<int>> get_human_move(const Player<int>& player) override {
        int x = 0, y = 0, num = 0;

        cout << player.get_name() << "'s turn\n";
        if (player.get_symbol() == 1)
            cout << "You can use: 1, 3, 5, 7, 9\n";
        else
            cout << "You can use: 2, 4, 6, 8\n";

        cout << "Enter row (0-2): ";
        cin >> x;
        cout << "Enter column (0-2): ";
        cin >> y;
        cout << "Enter number: ";
        cin >> num;

        if (cin.fail()) {                                   
            cin.clear();
            cin.ignore(1000, '\n');
            return nullopt;
        }

        return Move<int>(x, y, num);
    }
};
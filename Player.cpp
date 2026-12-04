#include "BoardGame_Framework.h"
#include "Player.h"
#include "Board.h"

using namespace std;

Class XONumPlayer : public bgf::Player<int>{
private:
	bool isOdd;
public:
	Player(std::string name, int Psymbol, bool odd, bgf::PlayerType type)
		: name(name), symbol(symbol), type(type) , isOdd(odd) {
	}

	bool GetisOdd() {
		return isOdd;
	}
	chose_move() override {
		get_Valid_moves() {
			const Board<int>* board = this->get_board_ptr();
			if (!board) return std::nullopt;
			std::vector<Move<int>> moves = board->get_valid_moves(this->symbol);
		}
	}
}

Class XONumRandomPlayer : public XONumPlayer{

public:
	chose_move() override {
	}
}

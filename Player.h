#include "BoardGame_Framework.h"
#include "Player.h"

using namespace std;

Class XONumPlayer : public bgf::Player<int>{
private:
	bool isOdd;
public:
	Player(std::string name, int Psymbol, bool odd, bgf::PlayerType type)
		: name(name), symbol(symbol), type(type) , isOdd(odd) {
	}

	bool GetisOdd();
	chose_move() override;
	}
}

Class XONumRandomPlayer : public XONumPlayer{

public:
	chose_move() override;
}



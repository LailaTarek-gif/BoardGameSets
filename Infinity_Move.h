#ifndef Infinity_Move_h
#define Infinity_Move_h
#include "BoardGame_Framework.h"


class Infinity_Move : public bgf::Move<char>{ 
public:
//constructor//
    Infinity_Move (int x, int y, char symbol) 
    : bgf::Move<char> (x, y, symbol)
    {
            
    } 
};

#endif //Infinity_Move_h

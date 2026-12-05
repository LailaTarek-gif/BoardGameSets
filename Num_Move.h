#ifndef Num_Move_h
#define Num_Move_h
#include "BoardGame_Framework.h"


class Num_Move : public bgf::Move<int>{ 
public:
//constructor//
    Num_Move (int x, int y, int symbol) 
    : bgf::Move<int> (x, y, symbol)
    {
            
    } 
};

#endif //Num_Move_h

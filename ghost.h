#pragma once
#include "enemy.h"
#include <cstdlib>  // For rand()
#include <ctime>
#include "random" // For time()

class ghost : public enemy {
public:
    ghost(point pos, point dir, char sign, board* currBoard_) : enemy(pos, dir, true, sign, currBoard_) {
    };
    void swapAlive()
    {
        active = true;
    }
    virtual void MoveEnemy() override;

};
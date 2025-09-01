#pragma once
#include <random>
#include "board.h"
#include "enemy.h"

class barrel :public enemy
{
private:
    point lastDirection;
    bool flag_explosion = false;
    enum namesDirection { UP, DOWN, LEFT, RIGHT, STAY };
    bool hitflag = false;
    int Countheight = 8;
    void draw(char ch) {
        gotoxy(position.getX(), position.getY());
        std::cout << ch;
    }
public:
    // barrel constructor
    barrel(point pos, point dir, board* currBoard_)
        : enemy(pos, dir, true, 'O', currBoard_),lastDirection(1,0) {
    }
    int getDonkeyPosX() const
    {
        return currBoard->getDonkeyKongPosition().getX();
    }
    int getDonkeyPosY() const
    {
        return currBoard->getDonkeyKongPosition().getY();
    }
    virtual void MoveEnemy() override;
    void drawExplosion()
    {
        draw('X');
    }
    void setActive(bool status) { // change Barrel status
        active = status;
    }
    void changeDirection(char directionChar);
    void setBoard(board* curr)
    {
        currBoard = curr;
    }
    void setPos(point dKongPosition);

    point getPosition() const // return barrel current position
    {
        return position;
    }
    point getDirectrion() const // return barrel current direction
    {
        return direction;
    }

    bool isActive() const {
        return active;
    }
    bool checkHit() const
    {
        return hitflag;
    }
    bool isExplosion() const
    {
        return flag_explosion;
    }
};
#pragma once
#include "ghost.h"
#include <random>
class SpecialGhost :public ghost
{
private:
	bool isClimbing = false;
	bool isGoingDown = false;
public:
	SpecialGhost(point pos, point dir, char sign, board* currBoard_) :ghost(pos, dir,sign,currBoard_) {};
    virtual void MoveEnemy()override;
	bool isLadderOnMe()
	{
		return (currBoard->isLadder(currBoard->getCharfromBoard(position)));
	}
	bool isFloorUnderMe()
	{
		return (currBoard->isFloor(currBoard->getCharfromBoard(position + point(0, 1))));
	}
	bool isLadderUnderMeAndImOnFloor()
	{
		return (currBoard->isFloor(currBoard->getCharfromBoard(position + point(0, 1))) && currBoard->isLadder(currBoard->getCharfromBoard(position + point(0, 2))));
	}
	bool isNextMoveUPFloor()
	{
		return (currBoard->isFloor(currBoard->getCharfromBoard(position + point(0, -1))));
	}
	bool validNextMove()
	{
		return (currBoard->isInBoard(position + direction) && currBoard->isFloor(currBoard->getCharfromBoard(position + direction + point(0, 1))));
	}
    bool getDownFlag() {
		return isGoingDown;
	}
	void setDownFlag(bool newFlagDown) {
		isGoingDown = newFlagDown;
	}
    bool getUpFlag() {
		return isClimbing;
	}
    void setUpFlag(bool newFlagUp) {
		isClimbing = newFlagUp;
	}
};


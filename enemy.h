#pragma once
#include "board.h"
#include "Steps.h"

class enemy {
protected:
	point position;
	point direction;
	bool active;
	char sign;
	board* currBoard = nullptr;
public:
	// enemy constructor
	enemy(point pos, point dir, bool isActive, char c, board* currBoard_) : position(pos), direction(dir), active(isActive), sign(c), currBoard(currBoard_) {};
	bool isalive()
	{
		return active;
	}
	virtual void MoveEnemy() = 0; // *** need to change cus its only for ghosts.

	point& getPosition()
	{
		return position;
	}
	point& getDirection()
	{
		return direction;
	}

	void changePosition(point newPos)
	{
		position = newPos;
		return;
	}
	void changeDirection(point Dir)
	{
		direction = Dir;
		return;
	}
	void killEnemey()
	{
		active = false;
	}
	void drawEnemy() {
		gotoxy(position.getX(), position.getY());
		std::cout << sign;
	}
	void eraseEnemy()
	{
		gotoxy(position.getX(), position.getY());
		std::cout << currBoard->getCharfromBoard(position);
	}
	static int getRandomNumber(int x, int x2)
	{
		int randomNumber = x + rand() % (x2 - x + 1);
		return randomNumber;
	}
};


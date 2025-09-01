#pragma once
#include "board.h"
 
class mario
{
private:
	bool isSilent;
	point pos;
	point currDir;

	board *newboard;

	enum Direction { UP, DOWN, LEFT, RIGHT, STAY };
	static constexpr char Keys[] = { 'w','x','a','d','s' };
	Direction* arr; //current and last directions
	static constexpr size_t numKeys = sizeof(Keys) / sizeof(Keys[0]);

	char m_mario = '@';

	static const int MAX_X = 79;
	static const int MAX_Y = 24;
	const int  m_startPos_X = 37;
	const int  m_startPos_Y = 23;

	bool flag_fall = false;
	bool dead = false;
	bool isWon = false;
	bool hasHammer = false;

	int countFloorsdown = 0;
	int jumpCount = 0;
	int countLive = 3;
	void draw(char ch) {
		if (!isSilent)
		{
			gotoxy(pos.getX(), pos.getY());
			std::cout << ch;
		}
	}
	point* directionArray;

public:
	mario(board *currboard,bool isSilent_) : newboard(currboard),isSilent(isSilent_) {
		arr = new Direction[2];
		directionArray = pos.dirArr();
	};
	~mario()
	{
		delete arr;
		delete directionArray;
	}

	int NumLives() const // return Currnt num life
	{
		return countLive;
	}

	bool isOnLadder(); // Check if mario is on ladder
	bool isOnFloor(); // Check if mario is on Floor
	bool isDead() const // Check if mario is dead
	{
		return dead;
	} 
	bool isOnFloorAbove() // Check if mario is above the floor
	{
		char check = newboard->getCharfromBoard(pos + point(0, -1));
		if (newboard->isFloor(check))
			return true;
		return false;

	} 
	bool isOnFloorUnder() // Check if mario is above the floor
	{
		char check = newboard->getCharfromBoard(pos + point(0, 1));
		if (newboard->isFloor(check))
			return true;
		return false;

	}
	bool validMoveY(); // Check if can move vertical
	bool validMoveX(); // Check if can move horizontal
	bool checkWin() const
	{
		return isWon;
	}// Check if reaching to end
	bool checkHammer() {
		return hasHammer;
	}
	bool fall();

	point getPosition() const// return mario currnt position
	{
		return pos;
	}// Return mario current position
	point getDirection() const
	{
		return currDir;
	}// Return mario current direction

	void restartLife()
	{
		countLive = 3;
		return;
	} // Restart mario life
	void deleteHammerfromBoard()
	{
		draw(' ');
	}
	void cancelHammer()
	{
		hasHammer = false;
	}
	void swapWin()
	{
		isWon = false;
		currDir.setPos(0, 0);
		return;
	}// Changing win to false.
	void setArr() // Setting prev and currnt direction to stay
	{
		arr[0] = STAY;
		arr[1] = STAY;
	}
	void setPos() // Setting mario to starting position
	{
		point startingPos;
		startingPos = newboard->getMarioPos();
		pos = startingPos;
	}
	void draw() {
		draw(m_mario);
	} // Draw mario
	void move(); // Function to move mario
	void jump(); // Function jump
	void drawback() {
		if (!newboard->isHammer(newboard->getCharfromBoard(pos)))
		{
			draw(newboard->getCharfromBoard(pos));
		}
		else
		{
			draw(' ');
		}
	}// Draw back the latter from board
	void erase() {
		draw(' ');
	}// Erase mario from currnt position
	bool KeyPressed(char ch); // Getting key pressed
	void changeDirection(Direction dir); // Changing direction according to keypressed// Fall mario acodring to right terms
	void changeStatus()
	{
		dead = true;
		cancelHammer();
		countLive--;
		return;
	}// Change mario status live and decrease life
	void getBackTolife() // Getting mario back to life.
	{
		dead = false;
		currDir.setPos(0, 0);
		return;
	}

};

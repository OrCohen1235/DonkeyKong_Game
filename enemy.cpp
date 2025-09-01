#include "enemy.h"

void enemy::MoveEnemy()
{
	point nextMove = position + direction;
	if (currBoard->isInBoard(nextMove))
	{
		position += direction;
	}
	else
	{
		direction.setPos(direction.getX() * -1, 0);
		position += direction;
	}
	return;
}

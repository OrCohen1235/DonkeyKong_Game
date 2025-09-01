#include "ghost.h"


void ghost::MoveEnemy()
{
    // Generate a random number between 0 and 1
    int chance = getRandomNumber(0, 100);

    // 5% chance to change direction, 95% chance to continue in the same direction
    if (chance <= 5) {
        // 5% chance to change direction (flip the X direction)
        direction.setPos(direction.getX() * -1, 0);
    }

    // Calculate the next position
    point nextMove = position + direction;
    point checkFloorUnder = nextMove;
    checkFloorUnder += point(0, 1); // Check if there is a floor under the next move

    // Check if the next move is valid (within board bounds and on the floor)
    if (currBoard->isInBoard(nextMove) && currBoard->isFloor(currBoard->getCharfromBoard(checkFloorUnder))) {
        // Move the enemy in the current direction
        position += direction;
    }
    else {
        // If the next move is invalid, flip direction
        direction.setPos(direction.getX() * -1, 0);
        position += direction;
    }
}

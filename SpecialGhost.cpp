#include "SpecialGhost.h"

void SpecialGhost::MoveEnemy()
{
    point nextPos;
    nextPos += position;
    nextPos += direction;

    point checkFloorUnder = position;
    checkFloorUnder += point(direction.getX(), 1);

    // Case 1: Check if there is a floor under me and I'm not on a ladder
    if (!currBoard->isInBoard(nextPos))
    {
        direction.setPos(direction.getX() * -1, direction.getY()* -1);
    }
    else if (isFloorUnderMe() && !isLadderUnderMeAndImOnFloor() && !isLadderOnMe())
    {
        if (validNextMove())
        {
            position += direction;
        }
        else
        {
            direction.setPos(direction.getX() * -1, 0);
            position += direction;
        }

    }
    else if (isLadderOnMe() && isFloorUnderMe() &&!isGoingDown || isClimbing)
    {

        if (isNextMoveUPFloor())
        {
            direction.setPos(1, 0);
            position += point(0, -2);
            isClimbing = false;
        }
        else
        {
            int chance = getRandomNumber(0, 100);
            if (chance >= 30) {
                direction.setPos(0, -1);
                isClimbing = true;
                position += direction;
            }
            else
            {
                position += direction;
            }
        }
    }
    else if (isLadderUnderMeAndImOnFloor() || isGoingDown)
    {
        if (!isGoingDown)
        {
            int chance = getRandomNumber(0, 100);
            if (chance <= 30) {
                direction.setPos(0, 1);
                position += point(0, 2);
                isGoingDown = true;
            }
            else
            {
                if (validNextMove())
                    position += direction;
            }
        }
        else
        {
            if (isLadderOnMe() && isFloorUnderMe())
            {
                direction.setPos(1, 0);
                isGoingDown = false;
                position += direction;   
            }
            else
            {
                position += direction;
            }
        }
    }
    else
    {
        if (!validNextMove())
        {
            direction.setPos(direction.getX() * -1, 0);
            position += direction;
        }
        else
        {
            std::cout<<"HELP ME";
        }
    }
}




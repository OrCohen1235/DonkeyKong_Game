#include "barrel.h"


void barrel::MoveEnemy()
{
    {
        char check = currBoard->getCharfromBoard(position + point(0, 1));
        if (!currBoard->isFloor(check))
        {
            Countheight--;
        }
        else
        {
            if (Countheight <= 0)
            {
                flag_explosion = true;
            }
            else
            {
                Countheight = 8;
            }
        }
        char checkHit;
        if (active) {
            changeDirection(check);
            if (currBoard->isInBoard(position + direction))
            {
                position += direction;
            }
            else
                active = false;
        }
        if (flag_explosion)
        {
            active = false;
        }

    }
}

void barrel::changeDirection(char directionChar)
{
    point* directions = position.dirArr();
    switch (directionChar) {
    case '=':  // Last direction
        direction = lastDirection;
        break;
    case '>':  // Right
        direction = directions[RIGHT];
        lastDirection = direction;
        break;
    case '<':  //Left
        direction = directions[LEFT];
        lastDirection = direction;
        break;
    default:
        direction = directions[DOWN];
        break;
    }
}

void barrel::setPos(point dKongPosition)
{
        int x = dKongPosition.getX();
        int y = dKongPosition.getY() + 1;
        x = getRandomNumber(x, x + 2);
        position.setPos(x, y);
}

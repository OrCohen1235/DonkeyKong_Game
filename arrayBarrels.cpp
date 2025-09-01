#include "arrayBarrels.h"

void arrayBarrels::addBarrel()
{
    static const int maxBarrels = 15;
    if (arr.size()<maxBarrels)
    {
        point dKongPos = currBoard->getDonkeyKongPosition();
        barrel b(point(0, 0), point(0, 1), currBoard);
        b.setPos(dKongPos);
        arr.push_back(b);
    }

        
}

bool arrayBarrels::updateBarrels(point marioPos,point marioLastPos,point* needToExplode)
{
    bool flag = false;
    for (int i = 0; i < arr.size(); i++) {
        point lastBarPos = arr[i].getPosition();
        arr[i].MoveEnemy();

        if (marioPos == arr[i].getPosition())
        {
            return true;
        }
        else if (marioLastPos == arr[i].getPosition() && marioPos == lastBarPos)
        {
            return true;
        }
        if (arr[i].isExplosion())
        {
            *needToExplode = arr[i].getPosition();
            flag = explosion(marioPos, arr[i]);
            if (flag == true)
            {
                return true;
            }
        }
        if (!arr[i].isActive())
        {
            removeBarrel(i);
        }


    }
    return flag;
}

bool arrayBarrels::explosion(point mario, barrel i) // Check if mario in is Explosion radius
{
        int barrelX = i.getPosition().getX();
        int barrelY = i.getPosition().getY();
        int marioX = mario.getX();
        int marioY = mario.getY();
        if (fabs(marioX - barrelX) <= 2 && fabs(marioY - barrelY) <= 2)
        {
            return true;
        }
        return false;
}

void arrayBarrels::removeBarrel(int index) 
{
    arr.erase(arr.begin() + index);
}

void arrayBarrels::resetBarrels()
{
    arr.clear();
}

void arrayBarrels::drawBarrels()
{
        for (int i = 0; i < arr.size(); i++)
        {
            arr[i].drawEnemy();
        }
}

void arrayBarrels::eraseBarrels()
{
          for (int i = 0; i < arr.size(); i++) {
            arr[i].eraseEnemy();
        }
}

void arrayBarrels::killBarrels(point marioPos,point marioDir, int* score)
{
    // Reverse iteration to avoid skipping ghosts when erasing
    for (int i = arr.size() - 1; i >= 0; i--) // Start from the last element
    {
        // Check if the ghost is at Mario's next position (or two steps forward)
        if (marioPos + marioDir == arr[i].getPosition() || marioPos + marioDir + marioDir == arr[i].getPosition() || (marioPos == (arr[i].getDirection() + arr[i].getPosition())))
        {
           arr.erase(arr.begin() + i); // Erase the ghost
            *score += 50; // Increase score
        }
    }
}







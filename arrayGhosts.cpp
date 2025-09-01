#include "arrayGhosts.h"

void arrayGhosts::CreateGhosts(board* currBoard_)
{
    currBoard = currBoard_;
    startingpos = currBoard->getGhostsPositions();

    for (int i = 0; i < startingpos.size(); i++)
    {
        ghost* newGhost;
        if (startingpos[i].kindOfGhost == 'x')
        {
            newGhost = new ghost(startingpos[i].ghostPos, point(1, 0), startingpos[i].kindOfGhost, currBoard_);
            if (currBoard->isFloor(currBoard->getCharfromBoard(newGhost->getPosition() + point(0, 1))))
            {
                ghostsArray.push_back(newGhost);
            }
        }
        else
        {
            SpecialGhost* newGhost_ = new SpecialGhost(startingpos[i].ghostPos, point(1, 0), startingpos[i].kindOfGhost, currBoard_);
            if (currBoard->isFloor(currBoard->getCharfromBoard(newGhost_->getPosition() + point(0, 1))))
            {
                ghostsArray.push_back(newGhost_);
            }
        }
    }
}

void arrayGhosts::drawGhosts()
{
    for (size_t i = 0; i < ghostsArray.size(); i++)
    {
            ghostsArray[i]->drawEnemy();
    }
}

void arrayGhosts::eraseGhosts()
{
    for (size_t i = 0; i < ghostsArray.size(); i++)
    {
            ghostsArray[i]->eraseEnemy();
    }
}

bool arrayGhosts::MoveGhosts(point marioPos, point marioLastPos)
{
    for (int i = 0; i < ghostsArray.size(); i++)
    {
        for (size_t j = i + 1; j < ghostsArray.size(); j++)
        {
            // Check if both ghosts are of the same type
                // If both are of the same type, check if their positions are the same
            if (ghostsArray[i]->getPosition() == ghostsArray[j]->getPosition())
            {
                // Swap directions if they are of the same type
                point tempDirection = ghostsArray[i]->getDirection();
                ghostsArray[i]->changeDirection(ghostsArray[j]->getDirection());
                ghostsArray[j]->changeDirection(tempDirection);

                if (typeid(*ghostsArray[i]) == typeid(SpecialGhost) && typeid(*ghostsArray[j]) == typeid(SpecialGhost))
                {
                    // Swap flags for SpecialGhosts (only if both are SpecialGhost)
                    auto* specialGhost = dynamic_cast<SpecialGhost*>(ghostsArray[i]);
                    auto* specialGhost2 = dynamic_cast<SpecialGhost*>(ghostsArray[j]);
                    if (specialGhost && specialGhost2)
                    {
                        // Swap special flags between two SpecialGhosts
                        bool tempUpFlag = specialGhost->getUpFlag();
                        bool tempDownFlag = specialGhost->getDownFlag();

                        specialGhost->setUpFlag(specialGhost2->getUpFlag());
                        specialGhost->setDownFlag(specialGhost2->getDownFlag());

                        specialGhost2->setUpFlag(tempUpFlag);
                        specialGhost2->setDownFlag(tempDownFlag);
                    }
                }
            }
    }

        // Move the ghost
        point lastPos = ghostsArray[i]->getPosition();
        ghostsArray[i]->MoveEnemy();

        // Check if Mario is at the ghost's position
        if (marioPos == ghostsArray[i]->getPosition())
        {
            return true;
        }

        // Check if both Mario and the ghost swapped places
        if (lastPos == marioPos && marioLastPos == ghostsArray[i]->getPosition())
        {
            return true;
        }
    }
    return false;
}


void arrayGhosts::resetGhosts()
{
    for (size_t i = 0; i < ghostsArray.size(); i++)
    {
        delete ghostsArray[i];  // Properly delete the ghost
    }
    ghostsArray.clear();  // Clear the vector after deleting the ghosts
}

void arrayGhosts::killGhosts(point marioPos, point marioDir, int* score)
{
    // Reverse iteration to avoid skipping ghosts when erasing
    for (int i = ghostsArray.size() - 1; i >= 0; i--) // Start from the last element
    {
        // Check if the ghost is at Mario's next position (or two steps forward)
        if (marioPos + marioDir == ghostsArray[i]->getPosition() || marioPos + marioDir + marioDir == ghostsArray[i]->getPosition())
        {
            ghostsArray.erase(ghostsArray.begin() + i); // Erase the ghost
            *score += 50; // Increase score
        }
    }
}

#pragma once
#include "ghost.h"
#include "SpecialGhost.h"
#include <vector>

class arrayGhosts
{
private:
    board* currBoard = nullptr;
    std::vector<whichGhost> startingpos;
    std::vector<ghost*> ghostsArray;  // Vector of pointers to ghost objects

public:
    arrayGhosts(board* currBoard_) : currBoard(currBoard_) {
    };
    // Destructor
    ~arrayGhosts()
    {
        // Delete all dynamically allocated ghost objects in the vector
        for (ghost* currentGhost : ghostsArray) {
            delete currentGhost;
        }
        ghostsArray.clear();  // Clear the vector (not needed for memory freeing, but good practice)
    }
    // Other member functions can be added here
    void CreateGhosts(board* currBoard_); //Creates ghosts from exist positions.
    void drawGhosts(); // Draw alive ghosts.
    void eraseGhosts(); // Erase alive ghosts.
    void resetGhosts(); //Reset ghost vector.
    void killGhosts(point marioPos, point marioDir, int* score); // Case that player pressed 'P', and kill the ghosts accoring to his position+direction.

    bool MoveGhosts(point marioPos, point marioLastPos); // Moving all the ghosts together.
    
};


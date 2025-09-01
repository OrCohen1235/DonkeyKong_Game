#include "barrel.h"


class arrayBarrels {
private:
    std::vector<barrel> arr;
    board* currBoard = nullptr;
    int x = 0;
    int y = 0;

public:
    arrayBarrels(board* currBoard_) :currBoard(currBoard_) {}

    bool updateBarrels(point marioPos, point marioLastPos, point* needToExplode);// Function to update active barrels position and check hit.
    bool explosion(point mario, barrel i);
    void addBarrel();// Function to add barrel to game.
    void removeBarrel(int index); // Remove barrel from game 
    void resetBarrels(); // Remove entire barrels from board.
    void drawBarrels(); // Draw entire active barrels
    void eraseBarrels(); // Delete entire active barrels
    void killBarrels(point marioPos,point marioDir, int* score);
    void changeBarrelDirection(int barrelIndex, char directionChar) // Change spesific barrel direction
    {
        if (barrelIndex >= 0 && barrelIndex < arr.size()) {
            arr[barrelIndex].changeDirection(directionChar);
        }
    }
    int numAliveBarrerls() const
    {
        return arr.size();
    }
       
    
};
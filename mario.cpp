#include "mario.h"

void mario::jump()
{
	// Determine jump direction based on the current direction
	jumpCount++;
	switch (arr[1]) {
	case LEFT:
	{
		if (newboard->isInBoard(pos + directionArray[LEFT])) {
			currDir.setPos(-1, -1);
		}
		else {
			currDir.setPos(0, 1); // Cannot jump in this direction if blocked
		}
		break;
	}
	case RIGHT:
	{
		if (newboard->isInBoard(pos + directionArray[RIGHT])) {
			currDir.setPos(1, -1);
		}
		else {
			currDir.setPos(0, 1); // Cannot jump in this direction if blocked
		}
		break;
	}
	case UP:
	case DOWN:
	case STAY:
		break;
	}

	// Jump only happens if not floor above
	if (!newboard->isFloor(newboard->getCharfromBoard(pos + currDir))) {
		if (newboard->isInBoard(pos + currDir)) {
			pos += currDir;  // Mario jumps
		}
	}
	else {
		flag_fall = fall(); // Switch to falling if hits the floor while jumping.
	}
}


bool mario::KeyPressed(char ch)
{
	Direction newd;
	for (size_t i = 0; i < numKeys; i++)
	{
		if (std::tolower(ch) == Keys[i])
		{
			newd = Direction(i);
			arr[1] = arr[0];
			arr[0] = newd;
			changeDirection(newd);
			return true;
		}
	}
	return false;
}

void mario::changeDirection(Direction dir)
{
	switch (dir)
	{
	case UP:
		currDir = directionArray[UP];
		break;
	case DOWN:
		currDir = directionArray[DOWN];
		break;
	case LEFT:
		currDir = directionArray[LEFT];
		break;
	case RIGHT:
		currDir = directionArray[RIGHT];
		break;
	case STAY:
		currDir = directionArray[STAY];
		break;
	default:
		break;
	}
}

bool mario::fall()
{
	char ch = newboard->getCharfromBoard(pos + directionArray[DOWN]);
	jumpCount = 0;
	// If Mario reaches the floor after falling
	if (newboard->isFloor(ch))
	{
		if (arr[1] != UP)  // Not falling due to a jump
		{
			switch (currDir.getX())
			{
			case 1:  // Moving right
				arr[0] = RIGHT;
				currDir.setPos(1, 0);
				break;
			case -1: // Moving left
				arr[0] = LEFT;
				currDir.setPos(-1, 0);
				break;
			case 0:   // No horizontal movement
				arr[0] = STAY;
				currDir.setPos(0, 0);
				break;
			default:
				break;
			}
		}
		else
		{
			arr[1] = STAY;  // Mario has landed after jump
		}
		return false;  // Mario has landed
	}
	else
	{
		// Handle the case where Mario is falling due to jumping
		if (arr[0] == UP)
		{
			// Handle Mario's fall after a jump (depends on his current direction)
			switch (arr[1])
			{
			case UP:
			case DOWN:
			case STAY:
				currDir.setPos(0, 1); // Falling straight down
				break;
			case LEFT:
				if (newboard->isInBoard(pos + point(-1, 1)))
				{
					currDir.setPos(-1, 1); // Moving left and down
				}
				else if (newboard->isInBoard(pos + directionArray[DOWN]))
				{
					currDir.setPos(0, 1); // Just fall straight down if not possible
				}
				break;
			case RIGHT:
				if (newboard->isInBoard(pos + point(1, 1)))
				{
					currDir.setPos(1, 1); // Moving right and down
				}
				else if (newboard->isInBoard(pos + directionArray[DOWN]))
				{
					currDir.setPos(0, 1); // Fall straight down
				}
				break;
			default:
				break;
			}
			char checkNextMove = newboard->getCharfromBoard(pos + currDir);
			if (newboard->isFloor(checkNextMove))
			{ // Update Mario's position
				currDir.setPos(0, 1);
				return true;
			}
		}
		else  // If Mario is just falling
		{
			// Handle Mario's fall direction
			switch (arr[0])
			{
			case UP:
			case DOWN:
			case STAY:
				currDir.setPos(0, 1);  // Falling straight down
				break;
			case LEFT:
				currDir.setPos(-1, 1);  // Falling left and down
				break;
			case RIGHT:
				currDir.setPos(1, 1);  // Falling right and down
				break;
			default:
				break;
			}
			// Check if the new position is valid (on the floor)
			char checkNextMove = newboard->getCharfromBoard(pos + currDir);
			if (newboard->isFloor(checkNextMove))
			{ // Update Mario's position
				currDir.setPos(0, 1);
				return true;
			}
		}
		return true;  // Mario is still falling
	}
}


bool mario::isOnLadder()
{
	if (newboard->getCharfromBoard(pos) == 'H')
		return true;
	return false;

}

bool mario::isOnFloor()
{
	char check = newboard->getCharfromBoard(pos + directionArray[DOWN]);
	if (newboard->isFloor(check))
		return true;
	return false;
}
bool mario::validMoveY()
{
	point position;
	position.changeX(pos.getX() + currDir.getX());
	position.changeY(pos.getY() + currDir.getY());
	if (newboard->isLadder(newboard->getCharfromBoard(position))) // If trying to climb
	{
		if (position.getY() != pos.getY()) {
			drawback();
		}
		return true;
	}
	if (isOnLadder() && arr[0] == UP) // If on upper stage of ladder
	{
		if (newboard->isFloor(newboard->getCharfromBoard(position))) // If floor above
		{
			drawback();
			pos.changeY(-2);
			currDir.setPos(0, 0);
			setArr();
			jumpCount = 0;
		}
		return true;
	}
	if (arr[0] == DOWN && newboard->isLadder(newboard->getCharfromBoard(pos + point(0, 2))))
	{
		drawback();
		pos.changeY(1);
		return true;
	}
	return false;
}

bool mario::validMoveX()
{
	{
		point position(0, 0);
		position += pos;
		position += directionArray[DOWN];
		char checkFloorUnder = newboard->getCharfromBoard(position);
		char checkLadder = newboard->getCharfromBoard(pos);
		if (pos.getX() + currDir.getX() > MAX_X || pos.getX() + currDir.getX() < 0) // Reached the end at first floor
		{
			currDir.setPos(0, 0);
			return false;
		}
		if (newboard->isWin(newboard->getCharfromBoard(pos)))
		{
			isWon = true;
		}
		if (isOnLadder() && !newboard->isFloor(checkFloorUnder))
		{
			return false;
		}
		if (newboard->isLadder(checkLadder)) // Case 1: Crossing by ladder
		{
			drawback();
			return true;
		}
		if (!newboard->isFloor(checkFloorUnder) || flag_fall)
		{
			flag_fall = fall();
			if (flag_fall)
				countFloorsdown++;
			else
			{
				countFloorsdown = 0;
			}
			if (isOnFloor())
			{
				currDir.setPos(currDir.getX(), 0);
				if (countFloorsdown > 4)
				{
					dead = true;
				}
			}
		}
		return true;
	}
}

void mario::move()
{
	if (!hasHammer)
	{
		char check=newboard->getCharfromBoard(pos);
		if (newboard->isHammer(check))
		{
			hasHammer = true;
			deleteHammerfromBoard();
			newboard->turnONHammerFlag();
		}
	}
	// If the character is jumping (direction is UP)
	if (arr[0] == UP && !isOnLadder()) {
		// If the character has jumped twice or is not on a ladder, perform a fall
		if (jumpCount >= 2 && !isOnLadder()) {
			flag_fall = fall();
			if (flag_fall || isOnFloorUnder()) {
				jumpCount = 0;
				flag_fall = true;
				// After the character falls, reset the jump count
			}// If there is no ladder or the jump is twice, perform the fall
		}
		// If the character hits the floor after jumping or is in the air
		if (flag_fall || (isOnFloorAbove() && newboard->isFloor(newboard->getCharfromBoard(pos + currDir))))
		{
			flag_fall = fall();
			jumpCount = 0;
			if (flag_fall) {
				countFloorsdown++;
				pos += currDir; // If the character is falling, update the position
			}
			else
			{
				if (currDir!=directionArray[UP])
				{
					pos += currDir;
				}
				countFloorsdown = 0;
			}
		}
		else {
				jump(); // Normal jump
			if (flag_fall)
			{
				jumpCount = 0;
			}
		}
	}
	else {
		// If the character is not jumping, move it
		if (!newboard->isInBoard(pos))
		{
			currDir.setPos(0, 0);
		}

		// Horizontal movement
		if (validMoveX()) {
			if (flag_fall && !isOnFloor()) {
				if (newboard->isInBoard(pos+currDir))
				{
					pos += currDir;
				}
				else
				{
					currDir.setPos(0, 1);
					pos += currDir;
				}
				 // If we are in fall condition, move the character
			}
			else {
				pos.changeX(currDir.getX());// Otherwise, move horizontally
			}
		}
		else {
			currDir.changeX(0); // Cannot move left/right if it's not possible
		}

		// Vertical movement (if the character is not on the floor, it will fall)
		if (validMoveY()) {
			pos.changeY(currDir.getY());
		}
		else {
			if (jumpCount >= 2)
			{
				jumpCount = 0;
			}
			currDir.changeY(0); // Cannot move up/down if it's not possible
		}
	}
	if (isOnFloor())
	{
		if (countFloorsdown > 4)
		{
			dead = true;
		}

	}

}

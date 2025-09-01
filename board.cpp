#include "board.h"
bool board::setBoard(const std::string& filename) {
	bool flagDonkey = false;
	bool flagPauline = false;
	bool flagMario = false;
	bool flagLegend = false;
	// Open the file for reading
	std::ifstream file(filename);
	int lineCount = 0;  // Track the current line in the file
	char ch;  // Variable to store the current character read from the file
	GhostsPositions.clear();  // Clear any previous ghost positions

	// Check if the file opened successfully
	if (file.is_open()) {
		// Loop through each line (up to MAX_Y lines)
		while (lineCount < MAX_Y) {
			int charCount = 0;  // Track the current character position in the line

			// Read each character until we reach the maximum number of characters (MAX_X) or end of line
			while (file.get(ch)) {
				// Switch statement to check the current character and take appropriate action
				switch (ch) {
				case Mario:
					// If the character is Mario, store Mario's starting position
					startingMarioPos.setPos(charCount, lineCount);
					ch = ' ';  // Replace Mario with a blank space
					flagMario = true;
					break;

				case Wall:
					// If the character is a Wall, replace it with a blank space
					ch = ' ';
					break;

				case Donkey:
					// If the character is Donkey Kong, store his position if not already done
					if (!flagDonkey) {
						DonkeyKongPos.setPos(charCount, lineCount);
						if (lineCount==MAX_Y-1)
						{
							flagDonkey = false;
						}
						else
						{
							flagDonkey = true;  // Mark that Donkey Kong's position has been set
						}
					}
					else {
						ch = ' ';  // If Donkey Kong position is already set, replace with blank
					}
					break;

				case Ghost:
					// If the character is a Ghost, store its position in the GhostsPositions vector
				{
					whichGhost newGhost;
					newGhost.ghostPos.setPos(charCount, lineCount); 
					newGhost.kindOfGhost = 'x';// Set the ghost's position
					GhostsPositions.push_back(newGhost);    // Add ghost to the vector
					ch = ' ';  // Replace Ghost with a blank space
				}
				break;
				case SpecialGhost:
					// If the character is a Ghost, store its position in the GhostsPositions vector
				{
					whichGhost newGhost;
					newGhost.ghostPos.setPos(charCount, lineCount);
					newGhost.kindOfGhost = 'X';// Set the ghost's position
					GhostsPositions.push_back(newGhost);    // Add ghost to the vector
					ch = ' ';  // Replace Ghost with a blank space
				}
				break;
				case Pauline:
					// If the character is Pauline, mark her position if not already done
					if (!flagPauline) {
						flagPauline = true;  // Mark that Pauline's position has been set
					}
					else {
						ch = ' ';  // If Pauline's position is already set, replace with blank
					}
					break;

				case Legend:
					// If the character is Legend, store the position of Legend
					LegendPos.setPos(charCount, lineCount);
					flagLegend = true;
					break;

				case Hammer:
					// If the character is a Hammer, store its position
					hammerPos.setPos(charCount, lineCount);
					break;

				default:
					// If the character is none of the above, do nothing
					break;
				}

				// If the end of the line is reached (new line or max column count), stop reading further characters
				if (ch == '\n' || charCount >= MAX_X) {
					break;
				}

				// Update the active board with the character at the specified position
				activeBoard[lineCount][charCount] = ch;
				charCount++;  // Move to the next character position
			}

			// Fill remaining columns with blank spaces if the line is shorter than MAX_X
			while (charCount < MAX_X) {
				activeBoard[lineCount][charCount] = ' ';
				charCount++;  // Move to the next character position
			}

			activeBoard[lineCount][MAX_X] = '\0';  // Null-terminate the line
			lineCount++;  // Move to the next line

			// If the end of the line wasn't reached, skip to the next line
			if (ch != '\n') {
				while (file.get(ch) && ch != '\n') {}
			}
		}

		// Close the file after reading
		file.close();
	}
	else {
		// Print an error message if the file cannot be opened
		return false;
	}

	// Check if Donkey Kong or Pauline's positions were not set, and print an error message if true
	if (!flagDonkey || !flagPauline || !flagMario || !flagLegend)
		return false;
	return true;

	
}



bool board::loadScreenFiles() {
	const std::string& directory = getCurrentDirectory();

	// Check if the directory exists and is accessible
	if (!fs::exists(directory) || !fs::is_directory(directory)) {
		std::cerr << "Directory does not exist or is not accessible: " << directory << std::endl;
	}

	// Initialize the vector before filling
	screenFiles.clear();

	// Iterate over all files in the directory
	for (const fs::directory_entry& entry : fs::directory_iterator(directory)) {
		// Check if it's a regular file and has the .screen extension, and if its name starts with "dkong_"
		if (entry.is_regular_file() && entry.path().extension() == ".screen" &&
			entry.path().stem().string().substr(0, 6) == "dkong_") {
			screenFiles.push_back(entry.path().string());  // Add valid screen file to the vector
		}
	}

	// Sort the vector alphabetically
	if (screenFiles.size()==0)
	{
		gotoxy(13, 25);
		std::cout << "COULDNT FIND AVAILABLE SCREENS" << '\n';
		gotoxy(13, 26);
		std::cout << "PLS TRY AGAIN";
		return false;
	}
	else
	{
		std::sort(screenFiles.begin(), screenFiles.end());
		return true;
	}


}



void board::clearBoard()
{
	{
		for (int y = 0; y < MAX_Y; y++)
		{
			for (int x = 0; x < MAX_X; x++)
			{
				activeBoard[y][x] = ' ';
			}

		}
	}
}

void board::printBoard(BoardNames name)
{
	if (!isSilent)
	{
		gotoxy(0, 0);
		const char** neededtoprint = nullptr;
		switch (name)
		{
		case BoardNames::GAMEOVER:
			neededtoprint = gameOverBoard;
			break;
		case BoardNames::FAIL:
			neededtoprint = failBoard;
			break;
		case BoardNames::VICTORY:
			neededtoprint = victoryBoard;
			break;
		case BoardNames::INSTRUCTIONS:
			neededtoprint = instructionsBoard;
			break;
		case BoardNames::MENU:
			neededtoprint = menuBoard;
			break;
		case BoardNames::PAUSE:
			neededtoprint = pauseBoard;
			break;
		default:
			break;
		}
		for (int i = 0; i < MAX_Y - 1; i++)
		{
			std::cout << neededtoprint[i];
		}
		std::cout << neededtoprint[MAX_Y - 1];
	}
}

void board::printCurrentBoard()
{
	if (!isSilent)
	{
		gotoxy(0, 0);
		for (int i = 0; i < MAX_Y - 1; i++)
		{
			std::cout << activeBoard[i];
		}
		std::cout << activeBoard[MAX_Y - 1];
	}
}
char board::getCharfromBoard(point p)
{
	if (p.getY() == MAX_Y)
	{
		return '=';
	}
	return activeBoard[p.getY()][p.getX()];

}

bool board::isWin(char check)
{
	if (check == '$')
	{
		return true;
	}
	return false;
}

bool board::isHammer(char check)
{
	if (check =='p' || check=='P')
	{
		return true;
	}
	return false;
}

void board::printAvailableBoards()
{
	gotoxy(0, 0);
	clearBoard();
	printCurrentBoard();

	for (size_t i = 0; i < screenFiles.size(); i++)
	{
		gotoxy(33, 10 + i);
		std::cout << "* "<<'('<< i<< ") ";  // Star with space before the content

		// Convert the full file path to a fs::path and extract just the filename (including extension)
		fs::path filePath(screenFiles[i]);
		std::cout << filePath.filename().string();  // Prints the filename with extension

		std::cout << " *";  // Star after the content
		std::cout << std::endl;
	}
}

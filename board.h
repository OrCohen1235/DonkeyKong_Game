#define _CRT_SECURE_NO_WARNINGS
#pragma once
#include "point.h"
#include "general.h"
#include <cstring>
#include <iostream>
#include <filesystem>
#include <vector>
#include <string>
#include <algorithm>
#include <fstream>
#include <random>


namespace fs = std::filesystem;
typedef struct
{
	point ghostPos;
	char kindOfGhost;
} whichGhost;

class board
{
private:
	bool isSilent;
	point startingMarioPos;
	point DonkeyKongPos;
	point LegendPos;
	point hammerPos;

	std::vector<whichGhost> GhostsPositions;
	bool flagHammer = false;
	 static constexpr int MAX_X = 80;
	 static constexpr int MAX_Y = 25;
	const char* gameOverBoard[25] =
	{
		"                                                                                ",
		"                                                                                ",
		"                                                                                ",
		"                                                                                ",
		"                                                                                ",
		"                                                                                ",
		"                       GGGGG    AAAAA   M     M   EEEEE                         ",
		"                       G       A     A  MM   MM   E                             ",
		"                       G  GG   AAAAAAA  M M M M   EEEE                          ",
		"                       G   G   A     A  M  M  M   E                             ",
		"                        GGGG   A     A  M     M   EEEEE                         ",
		"                                                                                ",
		"                                                                                ",
		"                                                                                ",
		"                        OOO    V     V   EEEEE   RRRRR                          ",
		"                       O   O   V     V   E       R    R                         ",
		"                       O   O   V     V   EEEE    RRRRR                          ",
		"                       O   O   V     V   E       R  R                           ",
		"                        OOO     VVVVV    EEEEE   R   RR                         ",
		"                                                                                ",
		"                                                                                ",
		"                                                                                ",
		"                                                                                ",
		"                                                                                ",
		"                                                                                "
	};
	const char* pauseBoard[25] =
	{
		"                                                                                ", //0  
		"                                                                                ", //1
		"                                                                                ", //2
		"                  PPPPPP      AAAAAA   UUU   UU    SSSSSSS    EEEEEEE           ", //3
		"                  PPPPPP      AAAAAA   UUU   UU    SSSSSSS    EEEEEEE           ", //4
		"                  PP   PP    AA    AA  UUU   UU    SS         EE                ", //5
		"                  PP   PP    AA    AA  UUU   UU    SS         EE                ", //6
		"                  PPPPPP     AAAAAAAA  UUU   UU    SSSSSSS    EEEEEEE           ", //7
		"                  PP         AA    AA  UUU   UU         SS    EE                ", //8
		"                  PP         AA    AA  UUU   UU         SS    EE                ", //9
		"                  PP         AA    AA  UUU   UU    SSSSSSS    EEEEEEE           ", //10
		"                  PP         AA    AA  UUU   UU         SS    EE                ", //11
		"                  PP         AA    AA  UUU   UU         SS    EE                ", //12
		"                  PP         AA    AA  UUU   UU    SSSSSSS    EEEEEEE           ", //13
		"                  PP         AA    AA  UUU   UU         SS    EE                ", //14
		"                  PP         AA    AA  UUU   UU         SS    EE                ", //15
		"                  PP         AA    AA  UUU   UU    SSSSSSS    EEEEEEE           ", //16
		"                  PP         AA    AA  UUU   UU    SSSSSSS    EEEEEEE           ", //17
		"                  PP         AA    AA  UUU   UU    SSSSSSS    EEEEEEE           ", //18
		"                  PP         AA    AA  UUU   UU         SS    EE                ", //19
		"                  PP         AA    AA   UUUUUU          SS    EE                ", //20
		"                  PP         AA    AA    UUUU      SSSSSSS    EEEEEEE           ", //21
		"                                                                                ", //22
		"                                                                                ",
		"                            Press ESCAPE To Continue                            "//23
	};

	const char* failBoard[25] =
	{
		"                                                                                ",//0	
		"                                                                                ",//1
		"                                                                                ",//2
		"                  FFFFFFFF     AAAAAA   IIIIIII    LLL                          ",//3
		"                  FFFFFFFF     AAAAAA   IIIIIII    LLL                          ",//4
		"                  FFFFFFFF    AA    AA    III      LLL                          ",//5
		"                  FFF         AA    AA    III      LLL                          ",//6
		"                  FFF         AA    AA    III      LLL                          ",//7
		"                  FFF         AA    AA    III      LLL                          ",//8
		"                  FFF         AA    AA    III      LLL                          ",//9
		"                  FFFFFFF     AAAAAAAA    III      LLL                          ",//10
		"                  FFFFFFF     AAAAAAAA    III      LLL                          ",//11
		"                  FFFFFFF     AAAAAAAA    III      LLL                          ",//12
		"                  FFF         AA    AA    III      LLL                          ",//13
		"                  FFF         AA    AA    III      LLL                          ",//14
		"                  FFF         AA    AA    III      LLL                          ",//15
		"                  FFF         AA    AA    III      LLL                          ",//16
		"                  FFF         AA    AA    III      LLL                          ",//17
		"                  FFF         AA    AA    III      LLL                          ",//18
		"                  FFF         AA    AA    III      LLL                          ",//19
		"                  FFF         AA    AA    III      LLLLLLLLLLL                  ",//20
		"                  FFF         AA    AA    III      LLLLLLLLLLL                  ",//21
		"                  FFF         AA    AA    III      LLLLLLLLLLL                  ",//22
		"                                                                                ",//23
		"                       YOU DIED!!!! PRESS 1 TO RESTART                          "//24
	};
	const char* menuBoard[25] =
	{//  01234567890123456789012345678901234567890123456789012345678901234567890123456789 
		"                                                                                ",//0
		"                                                                                ",//1
		"                                                                                ",//2
		"                                                                                ",//3
		"                                                                                ",//4
		"                                                                                ",//5
		"                                                                                ",//6
		"                                                                                ",//7
		"                        (1) Start a new game                                    ",//8
		"                        (2) Choose Map From List                                ", //9
		"                        (8) Present instructions and keys                       ",//10
		"                        (9) EXIT                                                ",//11
		"                                                                                ",//12
		"                                                                                ",//13
		"                                                                                ",//14
		"                                                                                ",//15
		"                                                                                ",//16
		"                                                                                ",//17
		"                                                                                ",//18
		"                                                                                ",//19
		"                                                                                ",//20
		"                                                                                ",//21
		"                                                                                ",//22
		"                                                                                ",//23
		"                                                                                ",//24
	};

	const char* instructionsBoard[25] =
	{
		"                        ******** Press Escape For Menu *********                ", // 0
		"                                                                                ", // 1
		"                                                                                ", // 2
		"                  ========================== Keys =========================     ", // 3
		"                                                                                ", // 4
		"                      -------------------------------------------               ", // 5
		"                      | LEFT:  a or A                            |              ", // 6
		"                      | RIGHT: d or D                            |              ", // 7
		"                      | UP / JUMP: w or W                        |              ", // 8
		"                      | DOWN: x or X                             |              ", // 9
		"                      | STAY: s or S                             |              ", // 10
		"                      | HIT: p or P                              |              ", // 11
		"                       -------------------------------------------              ", // 12
		"                  ===================== Instructions ========================   ", // 13 
		" - You are Mario(@), your goal is to get to Pauline ($) that is located at the  ", // 14
		"   top floor.                                                                   ", // 15
		" - Donkey Kong (&) will try and stop you by throwing barrels at you that will   ", // 16
		"   take one of your lives, you have three lives.                                ", // 17
		" - Climb ladders and jump when needed to avoid the barrels and reach the top!   ", // 18
		" - mario can grab hammer from map (He needs to collect it),and than he can kill.", // 19
		"                                                                                ",	// 20
		"                  ===================== Actions ===========================     ", // 21
		"                     - Use the keys to move and interact with the game -        ", // 22
		"                     - Use 'p' To Kill ghosts and barrels if hammer is ON -     ", // 23
		"                  =========================================================     ", // 24
	};

	const char* victoryBoard[25] =
	{
		"                                                                                ", // 0
		"                                                                                ", // 1
		"                                                                                ", // 2
		"               V     V   III   CCCCC TTTTT OOO    RRRR     Y   Y                ", // 3
		"               V     V    I   C        T   O   O  R   R    Y   Y                ", // 4
		"               V     V    I   C        T   O   O  RRRR     Y   Y                ", // 5
		"               V     V    I   C        T   O   O  R  R       Y                  ", // 6
		"                V   V     I   C        T   O   O  R   R      Y                  ", // 7
		"                 VVV     III   CCCCC   T    OOO   R   R      Y                  ", // 8
		"                                                                                ", // 9
		"                                                                                ", // 10
		"                      C O N G R A T U L A T I O N S !                           ", // 11
		"                                                                                ", // 12
		"                              Y O U   W I N !                                   ", // 13
		"                                                                                ", // 14
		"                        Press N to continue Next Level                          ", // 15
		"                                                                                ", // 16
		"                                                                                ", // 17
		"                                                                                ", // 18
		"                                                                                ", // 19
		"                                                                                ", // 20
		"                                                                                ", // 21
		"                                                                                ", // 22
		"                                                                                ", // 23
		"                                                                                ", // 24
	};
	char activeBoard[MAX_Y][MAX_X+1];
	std::vector<std::string> screenFiles;

public:
	board(bool isSilent_) : isSilent(isSilent_) {};
	enum BoardNames { GAMEOVER, FAIL, VICTORY, INSTRUCTIONS, MENU,PAUSE };

	static constexpr char Donkey = '&';
	static constexpr char Wall= 'Q';
	static constexpr char Pauline = '$';
	static constexpr char Mario = '@';
	static constexpr char Ghost = 'x';
	static constexpr char SpecialGhost = 'X';
	static constexpr char Legend = 'L';
	static constexpr char Hammer = 'p';
	void clearBoard();
	void printBoard(BoardNames name);
	void printCurrentBoard();
	void printAvailableBoards();
	void turnONHammerFlag()
	{
		flagHammer = true;
		activeBoard[hammerPos.getY()][hammerPos.getX()] = ' ';
	}
	void turnOFFHammerFlag()
	{
		flagHammer = false;
		activeBoard[hammerPos.getY()][hammerPos.getX()] = 'p';
	}
	
	point getMarioPos() const
	{
		return startingMarioPos;
	}
	point getDonkeyKongPosition()const
	{
		return DonkeyKongPos;
	}
	point getLegenedPos() const
	{
		return LegendPos;
	}

	int getNumScreensAvailable() const
	{
		return screenFiles.size();
	}

	bool loadScreenFiles();
	bool isFloor(char check)
	{
		if (check == '=' || check == '<' || check == '>')
		{
			return true;
		}
		return false;
	}
	bool isWin(char check);
	bool isLadder(char check)
	{
		if (check == 'H')
			return true;
		return false;
	}
	bool isInBoard(point p) const
	{
		if (p.getX() < 0 || p.getX() >= MAX_X || p.getY() < 0 || p.getY() >= MAX_Y)
			return false;
		return true;
	}
	bool isHammer(char check);
	bool setBoard(const std::string& boardName);

	const std::vector<whichGhost>& getGhostsPositions() const
	{
		return GhostsPositions;
	}
	const std::vector<std::string>* getScreenFiles() const {
		return &screenFiles;
	}
	std::string getCurrentDirectory() {
		return fs::current_path().string();
	}

	char getCharfromBoard(point p);
	void ResultsNotMatch()
	{
		clearBoard();
		printCurrentBoard();
		gotoxy(0, 0);
		std::cout <<" Results Not Match :/"<< std::endl;

	}
};


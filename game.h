#pragma once
#define _CRT_SECURE_NO_WARNINGS
#include "mario.h"
#include "arrayBarrels.h"
#include "arrayGhosts.h"
#include <conio.h>
#include "Results.h"
#include "Steps.h"
class gameLoading;
class game
{
private:
	bool isSave = false;
	bool isSilent;
	bool checkHit = false;
	arrayGhosts arrGhosts{ &currBoard };
	arrayBarrels arrBarrels{ &currBoard };
	const int ESC = 27;
	int count = 0;
	char PressedKey = 's';
	int score = 0;
	bool checkExistFile = false;
	const int BARREL_SPAWN_RATE = 15;
	Steps steps;
	
protected:
	board currBoard{ isSilent };
	Results results;
	std::string currentFile;
	mario player{&currBoard,isSilent };
	int screenNumber = 0;
	size_t numItration = 0;
	bool unmatching_result_found = false;
public:
	game(bool isSave_, bool isSilent_) : isSave(isSave_),isSilent(isSilent_) {};
    virtual void run();
	void saveFiles();
	void stillHasMoreStages(bool& canStart);
	void eraseGameObjects();
	void drawGameObjects();
	void handleHit(bool& hit);
	void spawnBarrel(int count);
	virtual void processKeyPresses(bool&hit);
	void HammerAnimation();
	void printFinalGoodMsg();
	void reset(board currboard);
	void freezegame();
	void gettingReadyToPlay();
	void drawExplosion(point posToExplode);
	bool LoadNextLevel();
	void draw1(char ch, int x, int y) {
		if (!isSilent)
		{
			gotoxy(x, y);
			std::cout << ch;
		}
	}
	virtual void Dead();
	void eraseExplosion(point posToExplode);
	virtual void freezegameCusDead();
	void freezeGameOnStart();
	void printHammerisActive()
	{
		gotoxy(0, 1);
		std::cout << "Hammer is On";
	}

	board getCurrBoard()
	{
		return currBoard;
	}

	const std::string& getScreen();

	void printLegend();
	void increaseScore();
	virtual bool menuGame();
	bool startNewGame(const std::string& file);
	bool chooseStage();
	void showError(const std::string& message);
	void showInstructions();
	void exitGame();
	virtual bool Win();
	void createResultsFileName()
	{
		size_t dotPos = currentFile.find('.');
		size_t dKongPos = currentFile.find("dkong");
		std::string fileName;

		if (dotPos != std::string::npos) {
			fileName = currentFile.substr(dKongPos, dotPos-dKongPos);
		}
		else {
			fileName = currentFile;
		}

		fileName += ".result";  //add ".result"
		currentFile = fileName;
	}
	void createStepsFileName()
	{
		size_t dotPos = currentFile.find('.');
		size_t dKongPos = currentFile.find("dkong");
		std::string fileName;

		if (dotPos != std::string::npos) {
			fileName = currentFile.substr(dKongPos, dotPos - dKongPos);
		}
		else {
			fileName = currentFile;
		}

		fileName += ".steps";  //add ".result"
		currentFile = fileName;
	}
	int getScore()
	{
		return score;
	}
	bool checkFinalScore();

};


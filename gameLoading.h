#pragma once
#include "game.h"
class gameLoading: public game
{
	Steps steps;

public:
	gameLoading(bool isSilent_) :game(false, isSilent_){};
	virtual void processKeyPresses(bool& hit) override;
	virtual bool menuGame() override;
	virtual void Dead() override;
	void LoadNewFiles();
	virtual bool Win()override;
	void checkResults(bool checkHitByBarrel, bool checkHitByGhost);
};


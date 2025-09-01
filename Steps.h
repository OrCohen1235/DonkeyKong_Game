#pragma once
#include <list>
#include <string>
class Steps
{
	long randomSeed = 0;
	std::list<std::pair<int, std::string>> steps;
public:
	static Steps loadSteps(const std::string& filename);
	void saveSteps(const std::string& filename) const;
	void addStep(const int numItration, const std::string step,const bool isSave);
	long getRandomSeed() const {
		return randomSeed;
	}
	void setRandomSeed(size_t seed) {
		randomSeed = seed;
	}
	bool isNextStepOnIteration(size_t iteration) const {
		return !steps.empty() && steps.front().first == iteration;
	}
	std::string popStep(size_t iteration) {
		std::string step = steps.front().second;
		steps.pop_front();
		return step;
	}
	void makeEmptyList()
	{
		steps.clear();
	}
};


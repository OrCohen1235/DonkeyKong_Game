#pragma once
#include <list>
#include <string>

class Results {
public:
	enum ResultValue { Dead, Finished,noResult };
	int score = 0;
private:
	std::list<std::pair<size_t, ResultValue>> results; // pair: iteration, result
public:
	static Results loadResults(const std::string& filename);
	void saveResults(const std::string& filename) const;
	void addResult(size_t iteration, ResultValue result) {
		results.push_back({ iteration, result });
	}
	std::pair<size_t, ResultValue> popResult() {
		if (results.empty()) return { 0, Results::noResult };
		auto result = results.front();
		results.pop_front();
		return result;
	}
	void goToNextResult()
	{
		results.pop_front();
	}
	bool isFinishedBy(size_t iteration) const {
		return results.empty() || (results.back().first == iteration && results.back().second == Finished);
	}
	void updateScoreToFile(int newScore)
	{
		score = newScore;
		return;
	}
	void makeEmptyList()
	{
		results.clear();
	}
	size_t getNextDeadIteration() const {
		if (!results.empty() && results.front().second == Dead) {
			return results.front().first;
		}
		else return 0;
	}
	size_t getNextWinIteration() const {
		if (!results.empty() && results.front().second == Finished) {
			return results.front().first;
		}
		else return 0;
	}


};
#include "Steps.h"
#include <stdexcept>
#include <fstream>
Steps Steps::loadSteps(const std::string& filename)
{
	Steps steps;
	std::ifstream steps_file(filename);
	if (!steps_file)
	{
		if (!steps_file) {
			// Throw an exception if the file doesn't exist or can't be opened
			throw std::runtime_error("Error: Could not open file " + filename);
		}
	}
	steps_file >> steps.randomSeed;
	size_t size;
	steps_file >> size;
	while (!steps_file.eof() && size-- != 0) {
		size_t iteration;
		std::string step;
		steps_file >> iteration >> step;
		steps.addStep(iteration, step,true);
	}
	steps_file.close();
	return steps;
}

void Steps::saveSteps(const std::string& filename) const
{
	std::ofstream steps_file(filename);
	steps_file << randomSeed << '\n' << steps.size();
	for (const auto& step : steps) {
		steps_file << '\n' << step.first << ' ' << step.second;
	}
	steps_file.close();
}

void Steps::addStep(const int numItration, const std::string step, const bool isSave)
{
	if (isSave)
	{
		steps.push_back(std::pair(numItration, step));
	}
}

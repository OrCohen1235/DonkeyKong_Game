#include "Results.h"
#include <fstream>

Results Results::loadResults(const std::string& filename) {
	std::ifstream results_file(filename);
	if (!results_file)
	{
			// Throw an exception if the file doesn't exist or can't be opened
		throw std::runtime_error("Error: Could not open file " + filename);
	}
	Results results;
	size_t size;
	results_file >> size;
	while (!results_file.eof() && size-- != 0) {
		size_t iteration;
		int result;
		results_file >> iteration >> result;
		results.addResult(iteration, static_cast<ResultValue>(result));
	}
	results_file >> results.score;
	return results;
}

void Results::saveResults(const std::string& filename) const {
	std::ofstream results_file(filename);
	results_file << results.size();
	for (const auto& result : results) {
		results_file << '\n' << result.first << ' ' << result.second;
	}
	results_file << '\n' << score;
	results_file.close();

}
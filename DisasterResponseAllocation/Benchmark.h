#pragma once

#include <vector>
#include <string>
#include "Incident.h"

using namespace std;

class Benchmark
{
private:

	// Loads incidents from a CSV file into a vector.
	vector<Incident> loadingCSV(const string& filename, int count);

	public:
	void runBenchmarking();
};
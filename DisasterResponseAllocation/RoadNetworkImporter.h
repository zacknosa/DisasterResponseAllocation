#pragma once

#include <string>
#include <vector>
#include "AdjacencyGraph.h"

using namespace std;

class RoadNetworkImporter
{
private:
	vector<string> parseLine(const string& line);

public:
	// Reads roads.csv (COUNTY_A,COUNTY_B,DISTANCE_MILES,ROAD_NAME) and adds each road to the graph
	void importCSV(const string& filename, AdjacencyGraph& graph);

};

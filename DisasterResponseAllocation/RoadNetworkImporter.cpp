#include "RoadNetworkImporter.h"
#include <fstream>
#include <iostream>

vector<string> RoadNetworkImporter::parseLine(const string& line)
{
	vector<string> fields;
	string field;

	// roads.csv has no quoted fields, so every comma separates two fields
	for (char character : line)
	{
		if (character == ',')
		{
			fields.push_back(field);
			field.clear();
		}

		else if (character != '\r')
		{
			field += character;
		}
	}

	// Add the last field
	fields.push_back(field);

	return fields;
}

void RoadNetworkImporter::importCSV(const string& filename, AdjacencyGraph& graph)
{
	ifstream file(filename);
	string line;

	if (!file.is_open())
	{
		cout << "Unable to open road CSV file." << endl;
		return;
	}

	// Skip the header line
	getline(file, line);

	// Read each road
	while (getline(file, line))
	{
		vector<string> fields = parseLine(line);

		// Ensure there are enough fields
		if (fields.size() != 4)
		{
			cout << "Invalid road line." << endl;
			continue;
		}

		string countyA = fields[0];
		string countyB = fields[1];
		int distance = stoi(fields[2]);

		graph.addEdge(countyA, countyB, distance);
	}
}

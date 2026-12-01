#pragma once

#include <string>
#include <vector>
#include "MaxHeap.h"
#include "HashTable.h"

using namespace std;

class StormDataCSVImporter
{
private:
	vector<string> parseLine(const string& line);
	int parseDamage(const string& damageStr);

public:
	void importCSV(const string& filename, MaxHeap& heap, HashTable& hashTable);

};
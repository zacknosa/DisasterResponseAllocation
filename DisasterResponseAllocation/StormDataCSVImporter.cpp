#include "StormDataCSVImporter.h"
#include <fstream>
#include <iostream>

vector<string> StormDataCSVImporter::parseLine(const string& line)
{
	vector<string> fields;
	string field;
	bool inQuotes = false;

	// Iterate through each character in the line
	for (char character : line)
	{
		if (character == '"')
		{
			inQuotes = !inQuotes;
		}
		
		else if (character == ',' && !inQuotes)
		{
			fields.push_back(field);
			field.clear();
		}
		
		else
		{
			field += character;
		}
	}

	// Add the last field
	fields.push_back(field);

	return fields;
}

int StormDataCSVImporter::parseDamage(const string& damageStr)
{
	if (damageStr.empty())
	{
		return 0;
	}
	
	char lastChar = damageStr.back();
	int multiplier = 1;
	bool hasSuffix = true;

	// Determine the multiplier based on the last character
	if (lastChar == 'K' || lastChar == 'k')
	{
		multiplier = 1000;
	}

	else if (lastChar == 'M' || lastChar == 'm')
	{
		multiplier = 1000000;
	}

	else if (lastChar == 'B' || lastChar == 'b')
	{
		multiplier = 1000000000;
	}

	// No K/M/B suffix, so the whole string is the number (e.g. "0" or "1500")
	else
	{
		hasSuffix = false;
	}

	// Only drop the last character when it is an actual suffix
	string numericPart = hasSuffix ? damageStr.substr(0, damageStr.size() - 1) : damageStr;
	if (numericPart.empty())
	{
		return 0;
	}

	int damageValue = stoi(numericPart) * multiplier;

	return damageValue;
}

void  StormDataCSVImporter::importCSV(const string& filename, MaxHeap& heap, HashTable& hashTable)
{
	ifstream file(filename);
	string line;
	
	if (!file.is_open())
	{
		cout << "Unable to open CSV file." << endl;
		return;
	}

	// Skip the header line
	getline(file, line);

	// Read each line of the CSV file
	while (getline(file, line))
	{
		vector<string> fields = parseLine(line);
	
		// Ensure there are enough fields
		if (fields.size() != 51)
		{
			cout << "Invalid line. " << endl;
			continue;
		
		}
		
		// Only importing Michigan county based incidents
		if (fields[8] != "MICHIGAN" || fields[13] != "C")
		{
			continue;
		}

		// Should make reading more reliable
		try
		{
			int id = stoi(fields[7]);
			string type = fields[12];
			string location = fields[15];
			int injuries = stoi(fields[20]) + stoi(fields[21]);
			int fatalities = stoi(fields[22]) + stoi(fields[23]);
			int damage = parseDamage(fields[24]);

			Incident incident(id, type, location, fatalities, injuries, damage);

			hashTable.addIncident(incident);
			heap.addIncident(incident);
		}
		catch (const exception&)
		{
			cout << "Skipping incident with invalid data (event id " << fields[7] << ")." << endl;
			continue;
		}
	}
}
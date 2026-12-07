#include "Benchmark.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <iomanip>
#include <random>
#include "MaxHeap.h"
#include "HashTable.h"
#include "UnsortedList.h"

using namespace std;
using namespace std::chrono;

// Loads incidents from a CSV file into a vector.
vector<Incident> Benchmark::loadingCSV(const string& filename, int count)
{
	vector<Incident> incidents;
	ifstream file(filename);
	
	if (!file.is_open())
	{
		cout << "Error opening file: " << filename << endl; 
		return incidents;
	}

	// Skip the header line
	string header;
	getline(file, header);

	// Read the incidents based on num provided
	while (incidents.size() < count && file.good())
	{
		string currLine;
		getline(file, currLine);


		// Skip empty lines
		if (currLine.empty()) 
		{
			continue;
		}

		// Parse the line into its components
		stringstream ss(currLine);
		string id, eventType, location, fatalities, injuries, monetaryDamage;
		
		getline(ss, id, ',');
		getline(ss, eventType, ',');
		getline(ss, location, ',');
		getline(ss, fatalities, ',');
		getline(ss, injuries, ',');
		getline(ss, monetaryDamage, ',');
		
		int currId = stoi(id);
		int currFatalities = stoi(fatalities);
		int currInjuries = stoi(injuries);
		int currMonetaryDamage = stoi(monetaryDamage);
		
		// Create an Incident object and add it to the vector
		Incident incident(currId, eventType, location, currFatalities, currInjuries, currMonetaryDamage);
		incidents.push_back(incident);
	}

	return incidents;
}

// Runs the benchmarking for the two implementations.
void Benchmark::runBenchmarking()
{
	int count;
	int choice;

	cout << "\nWhich amount of incidents would you like to process?" << endl;
	cout << "1. 1000" << endl;
	cout << "2. 5000" << endl;
	cout << "3. 10000" << endl;
	cout << "4. 50000" << endl;
	cout << "5. 100000" << endl << endl;
	cin >> choice;

	switch (choice)
	{
	case 1:
		count = 1000;
		break;
	case 2:
		count = 5000;
		break;
	case 3:
		count = 10000;
		break;
	case 4:
		count = 50000;
		break;
	case 5:
		count = 100000;
		break;
	default:
		cout << "Invalid choice." << endl;
		return;
	}

	// Load data into memory for equal comparison
	vector<Incident> testIncidents = loadingCSV("benchmark_incidents.csv", count);

	// Initialize the data structures
	MaxHeap testHeap;
	HashTable testTable;

	UnsortedList testList;

	// Benchmarking insertion for MaxHeap and HashTable
	auto start = steady_clock::now();

	for (const Incident& incident : testIncidents)
	{
		testHeap.addIncident(incident);
		testTable.addIncident(incident);
	}

	auto end = steady_clock::now();

	double elapsedTimeHH = duration<double, milli>(end - start).count();

	// Benchmarking insertion for UnsortedList
	start = steady_clock::now();

	for (const Incident& incident : testIncidents)
	{
		testList.addIncident(incident);
	}

	end = steady_clock::now();

	double elapsedTimeUL = duration<double, milli>(end - start).count();

	// Display insertion results
	cout << fixed << setprecision(6);
	cout << "Test completed for " << count << " incidents insertion." << endl;
	cout << "MaxHeap + HashTable insertion time: " << elapsedTimeHH << " ms" << endl;
	cout << "UnsortedList insertion time: " << elapsedTimeUL << " ms" << endl << endl;

	// Benchmarking Highest priority for MaxHeap and HashTable
	start = steady_clock::now();

	for (const Incident& incident : testIncidents)
	{
		testHeap.getHighestPriority();
	}

	end = steady_clock::now();

	elapsedTimeHH = duration<double, milli>(end - start).count();

	// Benchmarking Highest priority for UnsortedList
	start = steady_clock::now();

	for (const Incident& incident : testIncidents)
	{
		testList.getHighestPriority();
	}

	end = steady_clock::now();

	elapsedTimeUL = duration<double, milli>(end - start).count();

	// Display highest priority results
	cout << "MaxHeap + HashTable highest priority time: " << elapsedTimeHH << " ms" << endl;
	cout << "UnsortedList highest priority time: " << elapsedTimeUL << " ms" << endl << endl;

	// Benchmarking search by ID for MaxHeap and HashTable
	int searchCount = 100; // Number of searches to perform
	vector<int> searchIds;
	mt19937 generator(42);
	uniform_int_distribution<int> distribution(0, count - 1);

	// Generate random IDs to search for
	for (int i = 0; i < searchCount; i++)
	{
		int index = distribution(generator);
		searchIds.push_back(testIncidents[index].getId());
	}

	start = steady_clock::now();

	for (int id : searchIds)
	{
		testTable.searchIncident(id);
	}

	end = steady_clock::now();

	elapsedTimeHH = duration<double, milli>(end - start).count();

	// Benchmarking search by ID for UnsortedList
	start = steady_clock::now();

	for (int id : searchIds)
	{
		testList.searchIncident(id);
	}

	end = steady_clock::now();

	elapsedTimeUL = duration<double, milli>(end - start).count();

	// Display search results
	cout << "MaxHeap + HashTable search time: " << elapsedTimeHH << " ms" << endl;
	cout << "UnsortedList search time: " << elapsedTimeUL << " ms" << endl << endl;

	// Benchmarking dispatch for MaxHeap and HashTable
	start = steady_clock::now();

	while (!testHeap.isEmpty())
	{
		int id = testHeap.dispatchIncident();
		testTable.removeIncident(id);
	}
	end = steady_clock::now();

	elapsedTimeHH = duration<double, milli>(end - start).count();

	// Benchmarking dispatch for UnsortedList
	start = steady_clock::now();

	while (!testList.isEmpty())
	{
		testList.dispatchIncident();
	}
	end = steady_clock::now();

	elapsedTimeUL = duration<double, milli>(end - start).count();

	// Display dispatch results
	cout << "MaxHeap + HashTable dispatch time: " << elapsedTimeHH << " ms" << endl;
	cout << "UnsortedList dispatch time: " << elapsedTimeUL << " ms" << endl << endl;

}
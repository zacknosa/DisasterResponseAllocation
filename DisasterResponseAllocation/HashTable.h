#pragma once

#include <vector>
#include <list>
#include "Incident.h"
using namespace std;

class HashTable
{
private:
    vector<list<Incident>> buckets;
    int capacity;
	int incidentCount;

    int hashFunction(int id) const;
	
	// Resize helper functions
	double loadFactor() const;
	void rehash();

public:
	
	// Constructors
	HashTable();
	HashTable(int capacity);
	
	// Add an incident to the hash table
	void addIncident(const Incident& incident);
	
	// Finds incident in the hash table and returns it.
	Incident searchIncident(int id) const;
	
	// Finds incident in the hash table, removes it from the hash table.
	void removeIncident(int id);
	
	// Update an incident in the hash table.
	void updateIncident(const Incident& incident);

	// Checks for any incidents.
	bool isEmpty() const;
	
	// Returns the number of incidents.
	int size() const;
};
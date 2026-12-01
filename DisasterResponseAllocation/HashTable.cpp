#include "HashTable.h"
#include <iostream>

using namespace std;

// Constructors
HashTable::HashTable(int capacity)
{
	this->capacity = capacity;
	this->incidentCount = 0;
	buckets.resize(capacity);
}

// Default Constructor w/ capacity of 101 (Prime num)
HashTable::HashTable()
{
	this->capacity = 101;
	this->incidentCount = 0;
	buckets.resize(this->capacity);
}

// Hash function for indexing
int HashTable::hashFunction(int id) const
{
	return id % capacity;
}

// Helper function to calculate the load factor
double HashTable::loadFactor() const
{
	return static_cast<double>(incidentCount) / capacity;
}

// Helper function to resize the hash table
void HashTable::rehash()
{
	// Double capacity
	int newCapacity = capacity * 2;

	// Create new buckets for rehash
	vector<list<Incident>> newBuckets(newCapacity);

	// Rehashing
	for (const auto& bucket : buckets)
	{
		for (const Incident& incident : bucket)
		{
			int newIndex = incident.getId() % newCapacity;
			newBuckets[newIndex].push_back(incident);
		}
	}

	//Swap buckets and update capacity
	buckets.swap(newBuckets);
	capacity = newCapacity;
}
	
// Add an incident to the hash table
void HashTable::addIncident(const Incident& incident)
{
	int index = hashFunction(incident.getId());

	// Check for duplicate IDs
	for (const Incident& existingIncident : buckets[index])
	{
		if (existingIncident.getId() == incident.getId())
		{
			cout << "Incident with ID " << incident.getId() << " already exists. Cannot add duplicate." << endl;
			return;
		}
	}

	buckets[index].push_back(incident);
	incidentCount++;

	// Check load factor
	if (loadFactor() > 0.75)
	{
		rehash();
	}
}

// Finds incident in the hash table and returns it.
Incident HashTable::searchIncident(int id) const
{
	int index = hashFunction(id);

	for (const Incident& incident : buckets[index])
	{
		if (incident.getId() == id)
		{
			return incident;
		}
	}

	cout << "Incident with ID " << id << " not found." << endl;
	return Incident(-1, "", "", 0, 0, 0);
}

// Finds incident in the hash table, removes it from the hash table.
void HashTable::removeIncident(int id)
{
	int index = hashFunction(id);

	for (auto i = buckets[index].begin(); i != buckets[index].end(); ++i)
	{
		if (i->getId() == id)
		{
			buckets[index].erase(i);
			incidentCount--;
			return;
		}
	}

	cout << "Incident with ID " << id << " not found." << endl;
}

// Update an incident in the hash table.
void HashTable::updateIncident(const Incident& incident)
{
	int index = hashFunction(incident.getId());

	// Check for existance
	for (Incident& existingIncident : buckets[index])
	{
		if (existingIncident.getId() == incident.getId())
		{
			existingIncident = incident;
			return;
		}
	}

	cout << "Incident with ID " << incident.getId() << " not found. Cannot update." << endl;
}

// Checks for any incidents.
bool HashTable::isEmpty() const
{
	return incidentCount == 0;
}

// Returns the number of incidents.
int HashTable::size() const
{
	return incidentCount;
}
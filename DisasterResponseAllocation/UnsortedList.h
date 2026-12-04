#pragma once

#include <vector>
#include "Incident.h"
using namespace std;

class UnsortedList
{
private:
	vector<Incident> incidents;
	
public:

	// Constructor
	UnsortedList();
	
	// Add an incident to the list
	void addIncident(const Incident& incident);

	// Search for incident by ID
	Incident searchIncident(int id) const;
	
	// Finds highest priority incident in the list and returns it.
	Incident getHighestPriority() const;
	
	// Finds highest priority incident in the list, removes it from the list, and returns it.
	Incident dispatchIncident();
	
	// Checks for any incidents.
	bool isEmpty() const;
	
	// Returns the number of incidents.
	int size() const;
};
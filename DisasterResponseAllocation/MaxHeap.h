#pragma once

#include <Vector>
#include "Incident.h"
using namespace std;

class MaxHeap
{
private:
	    vector<Incident> incidentsHeap;

		// Helper functions to maintain the max-heap property
		void bubbleUp(int index);
		void bubbleDown(int index);

public:
	
	// Constructor
	MaxHeap();
	
	// Add an incident to the heap
	void addIncident(const Incident& incident);
	
	// Finds highest priority incident in the heap and returns it.
	Incident getHighestPriority() const;
	
	// Finds highest priority incident in the heap, removes it from the heap, and returns it.
	Incident dispatchIncident();
	
	// Checks for any incidents.
	bool isEmpty() const;
	
	// Returns the number of incidents.
	int size() const;
};


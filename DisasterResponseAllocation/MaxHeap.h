#pragma once

#include <Vector>
#include "Incident.h"
using namespace std;

// Node structure for heap
struct HeapNode
{
	int id;
	double priorityScore;
};

class MaxHeap
{
private:
	    vector<HeapNode> incidentsHeap;

		// Helper functions to maintain the max-heap property
		void bubbleUp(int index);
		void bubbleDown(int index);

public:
	
	// Constructor
	MaxHeap();
	
	// Add an incident to the heap
	void addIncident(const Incident& incident);
	
	// Finds highest priority incident ID in the heap and returns it.
	int getHighestPriority() const;
	
	// Finds highest priority incident in the heap, removes it from the heap, and returns it.
	int dispatchIncident();
	
	// Removes an incident from the heap by ID.
	void removeIncident(int id);

	// Checks for any incidents.
	bool isEmpty() const;
	
	// Returns the number of incidents.
	int size() const;
};


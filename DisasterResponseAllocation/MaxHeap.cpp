#include "MaxHeap.h"
#include <iostream>
#include <utility>

// Constructor (Vector class automatically initializes itself)
MaxHeap::MaxHeap()
{
}

// Add an incident to the heap
void MaxHeap::addIncident(const Incident& incident)
{
	// Add the incident to the end of the heap
	incidentsHeap.push_back(incident);

	// Bubble up the incident to maintain the max-heap property
	bubbleUp(incidentsHeap.size() - 1);
}

// Finds highest priority incident in the heap and returns it.
Incident MaxHeap::getHighestPriority() const
{
	if (incidentsHeap.empty())
	{
		cout << "No incidents available." << endl;
		return Incident(-1, "", "", 0, 0, 0);
	}

	return incidentsHeap[0];
}

// Finds highest priority incident in the heap, removes it from the heap, and returns it.
Incident MaxHeap::dispatchIncident()
{
	if (incidentsHeap.empty())
	{
		cout << "No incidents available." << endl;
		return Incident(-1, "", "", 0, 0, 0);
	}

	// Store the highest priority incident
	Incident highestPriorityIncident = incidentsHeap[0];
	
	// Move the last incident to the root and remove the last element
	incidentsHeap[0] = incidentsHeap.back();
	incidentsHeap.pop_back();
	
	// Bubble down the new root to maintain the max-heap property
	if (!incidentsHeap.empty())
	{
		bubbleDown(0);
	}

	// Update the status of the dispatched incident
	highestPriorityIncident.setStatus("Dispatched");

	return highestPriorityIncident;
}

// Checks for any incidents.
bool MaxHeap::isEmpty() const
{
	return incidentsHeap.empty();
}

// Returns the number of incidents.
int MaxHeap::size() const
{
	return incidentsHeap.size();
}

// Helper function to bubble up an incident to maintain the max-heap property
void MaxHeap::bubbleUp(int currIndex)
{
	while (currIndex > 0)
	{
		int parentIndex = (currIndex - 1) / 2;
		if (incidentsHeap[currIndex].getPriorityScore() > incidentsHeap[parentIndex].getPriorityScore())
		{
			swap(incidentsHeap[currIndex], incidentsHeap[parentIndex]);
			currIndex = parentIndex;
		}
		else
		{
			break;
		}
	}
}

// Helper function to bubble down an incident to maintain the max-heap property
void MaxHeap::bubbleDown(int currIndex)
{
	int size = incidentsHeap.size();
	
	while (2 * currIndex + 1 < size)
	{
		
		// Declare variables
		int leftChildIndex = 2 * currIndex + 1;
		int rightChildIndex = 2 * currIndex + 2;
		int largestIndex = currIndex;

		// Compare the current incident with its left children and find the largest
		if ((leftChildIndex < size) && (incidentsHeap[leftChildIndex].getPriorityScore() > incidentsHeap[largestIndex].getPriorityScore()))
		{
			largestIndex = leftChildIndex;
		}
		
		// Compare the current incident with its right children and find the largest
		if ((rightChildIndex < size) && (incidentsHeap[rightChildIndex].getPriorityScore() > incidentsHeap[largestIndex].getPriorityScore()))
		{
			largestIndex = rightChildIndex;
		}
		
		// If the largest incident is not the current incident, swap them and continue bubbling down
		if (largestIndex != currIndex)
		{
			swap(incidentsHeap[currIndex], incidentsHeap[largestIndex]);
			currIndex = largestIndex;
		}
		
		else
		{
			break;
		}
	}
}
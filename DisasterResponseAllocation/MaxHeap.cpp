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
	// Create a new heap node for the incident
	HeapNode newNode;
	newNode.id = incident.getId();
	newNode.priorityScore = incident.getPriorityScore();

	// Add the incident to the end of the heap
	incidentsHeap.push_back(newNode);

	// Bubble up the incident to maintain the max-heap property
	bubbleUp(incidentsHeap.size() - 1);
}

// Finds highest priority incident ID in the heap and returns it.
int MaxHeap::getHighestPriority() const
{
	if (incidentsHeap.empty())
	{
		cout << "No incidents available." << endl;
		return (-1);
	}

	return incidentsHeap[0].id;
}

// Finds highest priority incident in the heap, removes it from the heap, and returns it.
int MaxHeap::dispatchIncident()
{
	if (incidentsHeap.empty())
	{
		cout << "No incidents available." << endl;
		return -1;
	}

	// Store the highest priority incident ID
	int highestPriorityId = incidentsHeap[0].id;
	
	// Move the last incident to the root and remove the last element
	incidentsHeap[0] = incidentsHeap.back();
	incidentsHeap.pop_back();
	
	// Bubble down the new root to maintain the max-heap property
	if (!incidentsHeap.empty())
	{
		bubbleDown(0);
	}

	return highestPriorityId;
}

// Removes an incident from the heap by ID.
void MaxHeap::removeIncident(int id)
{
	int indexToRemove = -1;
	
	// Find the index of the incident to remove
	for (int i = 0; i < incidentsHeap.size(); ++i)
	{
		if (incidentsHeap[i].id == id)
		{
			indexToRemove = i;
			break;
		}
	}
	if (indexToRemove == -1)
	{
		cout << "Incident with ID " << id << " not found." << endl;
		return;
	}
	
	// Move the last incident to the index to remove and pop the last element
	incidentsHeap[indexToRemove] = incidentsHeap.back();
	incidentsHeap.pop_back();
	
	// Bubble down or up to maintain the max-heap property
	if (indexToRemove < incidentsHeap.size())
	{
		int parentIndex = (indexToRemove - 1) / 2;

		if (indexToRemove > 0 && incidentsHeap[indexToRemove].priorityScore > incidentsHeap[parentIndex].priorityScore)
		{
			bubbleUp(indexToRemove);
		}
		else
		{
			bubbleDown(indexToRemove);
		}
	}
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

		if (incidentsHeap[currIndex].priorityScore > incidentsHeap[parentIndex].priorityScore)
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
		if ((leftChildIndex < size) && (incidentsHeap[leftChildIndex].priorityScore > incidentsHeap[largestIndex].priorityScore))
		{
			largestIndex = leftChildIndex;
		}
		
		// Compare the current incident with its right children and find the largest
		if ((rightChildIndex < size) && (incidentsHeap[rightChildIndex].priorityScore > incidentsHeap[largestIndex].priorityScore))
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
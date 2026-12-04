#include "UnsortedList.h"
#include <iostream>

// Constructor (Vector class automatically initializes itself)
UnsortedList::UnsortedList()
{
}

// Add an incident to the list
void UnsortedList::addIncident(const Incident& incident)
{
	incidents.push_back(incident);
}

// Search for incident by ID
Incident UnsortedList::searchIncident(int id) const
{
	for (const Incident& incident : incidents)
	{
		if (incident.getId() == id)
		{
			return incident;
		}
	}

	// Return a default incident if not found
	cout << "Incident with ID " << id << " not found." << endl;
	return Incident(-1, "", "", 0, 0, 0);
}

// Finds highest priority incident in the list and returns it.
Incident UnsortedList::getHighestPriority() const
{
	// Declare variables
	int highestPiorityIndex = 0;

	// Return a default incident if the list is empty
	if (incidents.empty())
	{
		cout << "No incidents available." << endl;
		return Incident(-1, "", "", 0, 0, 0);
	}

	// Loop through the list to find the highest priority incident
	for (int i = 0; i < incidents.size(); ++i)
	{
		if (incidents[i].getPriorityScore() > incidents[highestPiorityIndex].getPriorityScore())
		{
			highestPiorityIndex = i;
		}
	}
	
	return incidents[highestPiorityIndex];
}

// Finds highest priority incident in the list, removes it from the list, and returns it.
Incident UnsortedList::dispatchIncident()
{
	// Declare variables
	int highestPiorityIndex = 0;

	// Return a default incident if the list is empty
	if (incidents.empty())
	{
		cout << "No incidents available." << endl;
		return Incident(-1, "", "", 0, 0, 0);
	}

	// Loop through the list to find the highest priority incident
	for (int i = 0; i < incidents.size(); ++i)
	{
		if (incidents[i].getPriorityScore() > incidents[highestPiorityIndex].getPriorityScore())
		{
			highestPiorityIndex = i;
		}
	}

	// Store the highest priority incident
	Incident dispatchedIncident = incidents[highestPiorityIndex];

	// Remove the highest priority incident from the list
	incidents.erase(incidents.begin() + highestPiorityIndex);

	return dispatchedIncident;
}

// Checks for any incidents.
bool UnsortedList::isEmpty() const
{
	return incidents.empty();
}

// Returns the number of incidents.
int UnsortedList::size() const
{
	return incidents.size();
}
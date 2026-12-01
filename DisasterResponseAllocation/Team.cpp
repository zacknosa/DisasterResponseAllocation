#include "Team.h"

// Constructor
Team::Team(string name, string location, string status)
{
	// Initialize variables
	this->name = name;
	this->location = location;
	this->status = status;
}

// Getters
string Team::getName() const
{
	return name;
}

string Team::getStatus() const
{
	return status;
}

string Team::getLocation() const
{
	return location;
}

// Setters
void Team::setStatus(string status)
{
	this->status = status;
}

void Team::setLocation(string location)
{
	this->location = location;
}

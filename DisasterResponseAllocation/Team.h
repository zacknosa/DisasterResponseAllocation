#pragma once

#include <string>
using namespace std;

class Team
{
private:

	// Variables
	string name;
	string status;
	string location;

public:

	// Constructor (team default status = "Available")
	// Possible status values: "Available", "Dispatched", "On scene"
	Team(string name, string location, string status = "Available");

	// Getters
	string getName() const;
	string getStatus() const;
	string getLocation() const;

	// Setters (name is the key used to look the team up, so it has no setter)
	void setStatus(string status);
	void setLocation(string location);
};

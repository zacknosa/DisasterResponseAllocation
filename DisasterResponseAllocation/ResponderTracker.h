#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include "Team.h"
#include "AdjacencyGraph.h"
using namespace std;

class ResponderTracker
{
private:
	// Hash table: team name -> Team. Lets us look up / update a responder in O(1).
	unordered_map<string, Team> teams;

	vector<string> names;

public:

	// Constructor: creates teams A, B, C, D, each at a random county
	// chosen from possibleLocations.
	ResponderTracker(const vector<string>& possibleLocations);

	// Returns the team names in order (A, B, C, D)
	vector<string> getTeamNames() const;

	// Finds a team by name and returns it.
	Team getTeam(const string& name) const;

	// Updates the status of the named team.
	void updateStatus(const string& name, const string& status);

	// Updates the current location of the named team.
	void updateLocation(const string& name, const string& location);

	// Checks whether a team with this name exists.
	bool hasTeam(const string& name) const;

	// Returns the number of teams.
	int size() const;

	// Dispatches the nearest available response team to the incidentCounty. Returns the team name or empty string if no team can reach it
	string dispatchNearest(const AdjacencyGraph& graph, const string& incidentCounty);
};

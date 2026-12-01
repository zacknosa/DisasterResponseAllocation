#include "ResponderTracker.h"
#include <cstdlib>
#include <ctime>
#include <climits>

// Constructor: create teams A, B, C, D at random starting counties.
ResponderTracker::ResponderTracker(const vector<string>& possibleLocations)
{
	// Seed the random number generator once so placements vary between runs.
	srand((unsigned int)time(0));

	string teamNames[4] = { "A", "B", "C", "D" };

	for (int i = 0; i < 4; i++)
	{
		// Pick a random county from the list for this team's start location.
		int randomIndex = rand() % possibleLocations.size();
		string startLocation = possibleLocations[randomIndex];

		Team team(teamNames[i], startLocation);
		teams.insert({ teamNames[i], team });
		names.push_back(teamNames[i]);
	}
}

// Returns the team names in order (A, B, C, D).
vector<string> ResponderTracker::getTeamNames() const
{
	return names;
}

// Finds a team by name and returns it.
Team ResponderTracker::getTeam(const string& name) const
{
	return teams.at(name);
}

// Updates the status of the named team.
void ResponderTracker::updateStatus(const string& name, const string& status)
{
	teams.at(name).setStatus(status);
}

// Updates the current location of the named team.
void ResponderTracker::updateLocation(const string& name, const string& location)
{
	teams.at(name).setLocation(location);
}

// Checks whether a team with this name exists.
bool ResponderTracker::hasTeam(const string& name) const
{
	return teams.count(name) > 0;
}

// Returns the number of teams.
int ResponderTracker::size() const
{
	return (int)teams.size();
}

// Dispatches the nearest available response team to the incidentCounty.
// Returns the name of the team dispatched, or an empty string if no team is available.
// Updates team status after the operation
string ResponderTracker::dispatchNearest(const AdjacencyGraph& graph, const string& incidentCounty)
{
	// No team has been selected yet.
	// closest distance is INT_MAX so that any team that can reach the incident will be closer than this
	string bestTeam = "";
	int closestDistance = INT_MAX;

	// Loop through all teams to find the closest available team
	for (const string& name : names)
	{
		// use the hash table we made to get the team object for this name
		Team team = teams.at(name);

		// If this team isn't available then skip over it
		if (team.getStatus() != "Available") continue;

		// Get the shortest path from the team's location to the incident county (Dijkstra)
		PathResult result = graph.shortestPath(team.getLocation(), incidentCounty);

		// If the team can reach the incident and is closer than the current best, update bestTeam and closestDistance
		if (result.found && result.distance < closestDistance)
		{
			bestTeam = name;
			closestDistance = result.distance;
		}
	}

	// If a team was found, send it and update its status + location
	if (!bestTeam.empty())
	{
		teams.at(bestTeam).setStatus("Dispatched");
		teams.at(bestTeam).setLocation(incidentCounty);
	}

	return bestTeam;
}

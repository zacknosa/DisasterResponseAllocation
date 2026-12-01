#include "ResponderTracker.h"
#include <cstdlib>
#include <ctime>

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

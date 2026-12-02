#pragma once

#include <string>
#include <vector>
#include <unordered_map>
using namespace std;

// A single road between two counties
struct Edge
{
	string neighbor;   // the county this road leads to
	int weight;        // distance / travel cost
	bool closed;       // true if this road is currently closed
};

// Result of a shortest-path search: whether a route exists, its total
// distance, and the counties along the way (from -> ... -> to)
struct PathResult
{
	bool found;
	int distance;
	vector<string> path;
};

class AdjacencyGraph
{
private:
	// Adjacency list: county name -> list of roads leaving that county.
	unordered_map<string, vector<Edge>> adj;

public:

	// Adds a two-way road between a and b with the given weight
	void addEdge(const string& a, const string& b, int weight);

	// Closes / reopens the road between a and b (both directions)
	void closeRoad(const string& a, const string& b);
	void openRoad(const string& a, const string& b);

	// Returns true if a direct road exists between a and b
	bool hasRoad(const string& a, const string& b) const;

	// BFS
	bool isReachable(const string& from, const string& to) const;

	// Dijkstra: shortest route
	PathResult shortestPath(const string& from, const string& to) const;

	// Returns every county name in the graph
	vector<string> getNodes() const;
};

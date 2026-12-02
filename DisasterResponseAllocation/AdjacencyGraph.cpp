#include "AdjacencyGraph.h"
#include <queue>
#include <unordered_set>
#include <climits>
#include <algorithm>
#include <functional>
#include <utility>

// Helper: set the 'closed' state of the edge from 'a' to 'b' (one direction).
static void setEdgeClosed(unordered_map<string, vector<Edge>>& adj,
	const string& a, const string& b, bool closed)
{
	if (adj.count(a) == 0) return;
	for (Edge& edge : adj[a])
	{
		if (edge.neighbor == b)
		{
			edge.closed = closed;
		}
	}
}

// Adds a two-way road between a and b with the given weight.
void AdjacencyGraph::addEdge(const string& a, const string& b, int weight)
{
	adj[a].push_back({ b, weight, false });
	adj[b].push_back({ a, weight, false });
}

// Closes the road between a and b (both directions).
void AdjacencyGraph::closeRoad(const string& a, const string& b)
{
	setEdgeClosed(adj, a, b, true);
	setEdgeClosed(adj, b, a, true);
}

// Reopens the road between a and b (both directions).
void AdjacencyGraph::openRoad(const string& a, const string& b)
{
	setEdgeClosed(adj, a, b, false);
	setEdgeClosed(adj, b, a, false);
}

// Returns true if a direct road exists between a and b (regardless of open/closed)
bool AdjacencyGraph::hasRoad(const string& a, const string& b) const
{
	if (adj.count(a) == 0) return false;
	for (const Edge& edge : adj.at(a))
	{
		if (edge.neighbor == b) return true;
	}
	return false;
}

// BFS: is there any open path from 'from' to 'to'?
bool AdjacencyGraph::isReachable(const string& from, const string& to) const
{
	if (adj.count(from) == 0 || adj.count(to) == 0) return false;
	if (from == to) return true;

	unordered_set<string> visited;
	queue<string> toVisit;

	toVisit.push(from);
	visited.insert(from);

	while (!toVisit.empty())
	{
		string current = toVisit.front();
		toVisit.pop();

		// adj.at() because this method is const.
		for (const Edge& edge : adj.at(current))
		{
			if (edge.closed) continue;              // can't use a closed road
			if (visited.count(edge.neighbor)) continue;

			if (edge.neighbor == to) return true;

			visited.insert(edge.neighbor);
			toVisit.push(edge.neighbor);
		}
	}

	return false;
}

// Dijkstra: shortest open route from 'from' to 'to'.
PathResult AdjacencyGraph::shortestPath(const string& from, const string& to) const
{
	PathResult result{ false, 0, {} };
	if (adj.count(from) == 0 || adj.count(to) == 0) return result;

	// Shortest known distance to each county, and the county we came from.
	unordered_map<string, int> dist;
	unordered_map<string, string> prev;
	for (const auto& pair : adj)
	{
		dist[pair.first] = INT_MAX;
	}
	dist[from] = 0;

	// Min-heap of (distance, county); smallest distance comes out first.
	priority_queue<pair<int, string>,
		vector<pair<int, string>>,
		greater<pair<int, string>>> pq;
	pq.push({ 0, from });

	while (!pq.empty())
	{
		int currentDist = pq.top().first;
		string current = pq.top().second;
		pq.pop();

		// Skip stale entries left in the heap.
		if (currentDist > dist[current]) continue;

		if (current == to) break;   // reached the target with its final distance

		for (const Edge& edge : adj.at(current))
		{
			if (edge.closed) continue;

			int newDist = currentDist + edge.weight;
			if (newDist < dist[edge.neighbor])
			{
				dist[edge.neighbor] = newDist;
				prev[edge.neighbor] = current;
				pq.push({ newDist, edge.neighbor });
			}
		}
	}

	// Unreachable.
	if (dist[to] == INT_MAX) return result;

	// Rebuild the route by walking back-pointers from 'to' to 'from'.
	vector<string> path;
	string step = to;
	while (step != from)
	{
		path.push_back(step);
		step = prev[step];
	}
	path.push_back(from);
	reverse(path.begin(), path.end());

	result.found = true;
	result.distance = dist[to];
	result.path = path;
	return result;
}

// Returns every county name in the graph.
vector<string> AdjacencyGraph::getNodes() const
{
	vector<string> nodes;
	for (const auto& pair : adj)
	{
		nodes.push_back(pair.first);
	}
	return nodes;
}

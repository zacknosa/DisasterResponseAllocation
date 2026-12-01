// DisasterResponseAllocation.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <string>
#include "Incident.h"
#include "UnsortedList.h"
#include "MaxHeap.h"
#include "HashTable.h"
#include "ResponderTracker.h"
#include "AdjacencyGraph.h"
using namespace std;

// Builds a small hardcoded graph of Michigan counties with random distances
AdjacencyGraph buildMichiganGraph()
{
    AdjacencyGraph graph;
    graph.addEdge("WAYNE", "OAKLAND", 25);
    graph.addEdge("WAYNE", "MACOMB", 20);
    graph.addEdge("WAYNE", "WASHTENAW", 30);
    graph.addEdge("OAKLAND", "MACOMB", 18);
    graph.addEdge("OAKLAND", "GENESEE", 40);
    graph.addEdge("MACOMB", "GENESEE", 50);
    graph.addEdge("WASHTENAW", "INGHAM", 50);
    graph.addEdge("GENESEE", "INGHAM", 55);
    graph.addEdge("INGHAM", "KENT", 65);
    graph.addEdge("KENT", "OTTAWA", 25);
    return graph;
}

// Prints a shortest-path result as "A -> B -> C (distance)" or a no-route message
void printRoute(const string& from, const string& to, const PathResult& result)
{
    cout << from << " -> " << to << ": ";
    if (!result.found)
    {
        cout << "no route (unreachable)" << endl;
        return;
    }
    for (size_t i = 0; i < result.path.size(); i++)
    {
        cout << result.path[i];
        if (i + 1 < result.path.size()) cout << " -> ";
    }
    cout << " (distance " << result.distance << ")" << endl;
}

int main()
{
    // Tests for heap class bubble up and down
    /*
    MaxHeap heap;

    heap.addIncident(Incident(1, "Flood", "Michigan", 0, 5, 6));
    heap.addIncident(Incident(2, "Tornado", "Ohio", 3, 12, 9));
    heap.addIncident(Incident(3, "Thunderstorm", "Indiana", 0, 1, 3));
    heap.addIncident(Incident(4, "Wildfire", "California", 5, 10, 10));
    heap.addIncident(Incident(5, "Hail", "Texas", 0, 2, 4));
    heap.addIncident(Incident(6, "Hurricane", "Florida", 10, 20, 10));
    heap.addIncident(Incident(7, "Blizzard", "Michigan", 1, 4, 7));

    cout << "Heap size: " << heap.size() << endl;

    while (!heap.isEmpty())
    {
        Incident dispatched = heap.dispatchIncident();

        cout << dispatched.getEventType()
            << " | Priority: " << dispatched.getPriorityScore()
            << " | Status: " << dispatched.getStatus() << endl;
    }

    cout << "Remaining incidents: " << heap.size() << endl;
    */

    // Build the Michigan county graph
    AdjacencyGraph graph = buildMichiganGraph();

    // place 4 responder teams at random counties (adding graph nodes)
    ResponderTracker tracker(graph.getNodes());

    cout << "--- Responder teams ---" << endl;
    for (const string& name : tracker.getTeamNames())
    {
        Team team = tracker.getTeam(name);
        cout << "Team " << team.getName()
            << " | Status: " << team.getStatus()
            << " | Location: " << team.getLocation() << endl;
    }

    // Connectivity and routing, before and after road closures
    cout << "\n--- Connectivity (BFS) ---" << endl;
    cout << "WAYNE -> OTTAWA reachable? "
        << (graph.isReachable("WAYNE", "OTTAWA") ? "yes" : "no") << endl;

    cout << "\n--- Routing (Dijkstra) ---" << endl;
    printRoute("WAYNE", "OTTAWA", graph.shortestPath("WAYNE", "OTTAWA"));
    printRoute("WAYNE", "GENESEE", graph.shortestPath("WAYNE", "GENESEE"));

    // Close KENT-OTTAWA: OTTAWA's only road, so it becomes unreachable
    cout << "\n--- Closing road KENT-OTTAWA ---" << endl;
    graph.closeRoad("KENT", "OTTAWA");
    cout << "WAYNE -> OTTAWA reachable? "
        << (graph.isReachable("WAYNE", "OTTAWA") ? "yes" : "no") << endl;
    printRoute("WAYNE", "OTTAWA", graph.shortestPath("WAYNE", "OTTAWA"));

    // Close OAKLAND-GENESEE: still reachable, but the route reroutes (takes longer)
    cout << "\n--- Closing road OAKLAND-GENESEE ---" << endl;
    graph.closeRoad("OAKLAND", "GENESEE");
    printRoute("WAYNE", "GENESEE", graph.shortestPath("WAYNE", "GENESEE"));


    // Example: Dispatch the nearest available team to an incident in WAYNE
	// Expected dispatch order by priority score: Wildfire (2), Tornado (4), Flood (1), Hail (3)
	cout << "\n--- Dispatching nearest available team to incidents ---" << endl;
	MaxHeap incidentHeap;
	HashTable incidentTable;

	vector<Incident> incidents = {
		Incident(1, "Flood", "WAYNE", 0, 5, 6),
		Incident(2, "Wildfire", "GENESEE", 5, 10, 10),
		Incident(3, "Hail", "OTTAWA", 0, 2, 4),
		Incident(4, "Tornado", "INGHAM", 1, 6, 7)
	};

	// Heap decides which incident is next; hash table holds the full incident by ID
	for (const Incident& incident : incidents)
	{
		incidentHeap.addIncident(incident);
		incidentTable.addIncident(incident);
	}

    while (!incidentHeap.isEmpty())
    {
        int incidentId = incidentHeap.dispatchIncident();
        Incident incident = incidentTable.searchIncident(incidentId);
        incidentTable.removeIncident(incidentId);
		// Dispatch the nearest available team to the incident's location
        string team = tracker.dispatchNearest(graph, incident.getLocation());

        if (team.empty())
        {
			cout << "No available team to dispatch for " << incident.getEventType() << " in " << incident.getLocation() << " (priority: " << incident.getPriorityScore() << ")" << endl;
        }
        else
		{
			cout << "Dispatched team " << team << " to " << incident.getEventType() << " in " << incident.getLocation() << " (priority: " << incident.getPriorityScore() << ")" << endl;
		}
    }

    return 0;
}
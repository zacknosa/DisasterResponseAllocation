// DisasterResponseAllocation.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <vector>
#include <string>
#include "Incident.h"
#include "MaxHeap.h"
#include "HashTable.h"
#include "ResponderTracker.h"
#include "AdjacencyGraph.h"
#include "RoadNetworkImporter.h"
#include "StormDataCSVImporter.h"
using namespace std;

// Prints a shortest-path result as "A -> B -> C (distance)" or a no route message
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

// Prints each responder team's name, status, and location
void printTeams(const ResponderTracker& tracker)
{
    cout << "--- Responder teams ---" << endl;
    for (const string& name : tracker.getTeamNames())
    {
        Team team = tracker.getTeam(name);
        cout << "Team " << team.getName()
            << " | Status: " << team.getStatus()
            << " | Location: " << team.getLocation() << endl;
    }
}

// Shows connectivity with BFS and Dijkstra routing, before and after road closures
void demoRoadClosures(AdjacencyGraph& graph)
{
    cout << "\n--- Routing (Dijkstra) ---" << endl;
    printRoute("WAYNE", "KENT", graph.shortestPath("WAYNE", "KENT"));
    printRoute("WAYNE", "MARQUETTE", graph.shortestPath("WAYNE", "MARQUETTE"));

    // Close CLINTON-IONIA: KENT is still reachable, but the route reroutes
    cout << "\n--- Closing road CLINTON-IONIA ---" << endl;
    graph.closeRoad("CLINTON", "IONIA");
    printRoute("WAYNE", "KENT", graph.shortestPath("WAYNE", "KENT"));

    // Close the Mackinac Bridge
    cout << "\n--- Closing the Mackinac Bridge (CHEBOYGAN-MACKINAC) ---" << endl;
    graph.closeRoad("CHEBOYGAN", "MACKINAC");
    cout << "WAYNE -> MARQUETTE reachable? "
        << (graph.isReachable("WAYNE", "MARQUETTE") ? "yes" : "no") << endl;
    printRoute("WAYNE", "MARQUETTE", graph.shortestPath("WAYNE", "MARQUETTE"));

    // Reopen both roads so dispatching uses the full network
    graph.openRoad("CLINTON", "IONIA");
    graph.openRoad("CHEBOYGAN", "MACKINAC");
}

// Sends the nearest available team to each incident, highest priority first. If no team can respond then it stops and the rest of the incidents stay in the queue
void dispatchIncidents(MaxHeap& heap, HashTable& table, ResponderTracker& tracker, const AdjacencyGraph& graph)
{
    cout << "\n--- Dispatching nearest available team to incidents ---" << endl;
    while (!heap.isEmpty())
    {
        // Look at the top incident without removing it yet
        int incidentId = heap.getHighestPriority();
        Incident incident = table.searchIncident(incidentId);

        string team = tracker.dispatchNearest(graph, incident.getLocation());
        if (team.empty())
        {
            cout << "No available team for " << incident.getEventType() << " in " << incident.getLocation()
                << " (priority: " << incident.getPriorityScore() << ")" << endl;
            break;
        }

        // A team is dispatched to the incident, so the incident leaves the queue
        heap.dispatchIncident();
        table.removeIncident(incidentId);
        cout << "Dispatched team " << team << " to " << incident.getEventType() << " in " << incident.getLocation()
            << " (priority: " << incident.getPriorityScore() << ")" << endl;
    }
    cout << heap.size() << " incidents still waiting for a team" << endl;
}

int main()
{
    // 1. Load the county road network
    AdjacencyGraph graph;
    RoadNetworkImporter roadImporter;
    roadImporter.importCSV("roads.csv", graph);

    // 2. Place responder teams at random counties
    ResponderTracker tracker(graph.getNodes());
    printTeams(tracker);

    // 3. Load Michigan storm incidents into the priority queue (heap) and lookup table (hash table)
    MaxHeap incidentHeap;
    HashTable incidentTable;
    StormDataCSVImporter stormImporter;
    stormImporter.importCSV("StormEvents_details-ftp_v1.0_d2019_c20261119.csv", incidentHeap, incidentTable);
    cout << "\nLoaded " << incidentHeap.size() << " incidents" << endl;

    // 4. Show routing and road closures
    demoRoadClosures(graph);

    // 5. Dispatch teams to the highest priority incidents
    dispatchIncidents(incidentHeap, incidentTable, tracker, graph);

    return 0;
}

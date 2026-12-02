#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include <cstdlib>
#include <unordered_map>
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

// Reads a whole line of input. Exits cleanly if input ends (e.g. Ctrl+D)
string readLine(const string& input)
{
    cout << input;
    string line;
    if (!getline(cin, line))
    {
        cout << "\nInput closed. Exiting." << endl;
        exit(0);
    }
    return line;
}

// Reads a line and converts it to uppercase, so "wayne" matches "WAYNE" in the data
string readUpper(const string& input)
{
    string line = readLine(input);
    for (char& c : line)
    {
        c = toupper((unsigned char)c);
    }
    return line;
}

// Keeps asking until the user types a whole number
int readInt(const string& input)
{
    while (true)
    {
        string line = readLine(input);
        try
        {
            size_t used = 0;
            int value = stoi(line, &used);

            // Reject input like "3abc" where only part of the line is a number
            if (used == line.size())
            {
                return value;
            }
        }
        catch (...)
        {
            // Not a number (or too big), so ask again
        }
        cout << "Please enter a whole number." << endl;
    }
}

// Prints every stat stored for one incident
void printIncident(const Incident& incident)
{
    cout << "\n--- Incident " << incident.getId() << " ---" << endl;
    cout << "Event type:      " << incident.getEventType() << endl;
    cout << "Location:        " << incident.getLocation() << endl;
    cout << "Fatalities:      " << incident.getFatalities() << endl;
    cout << "Injuries:        " << incident.getInjuries() << endl;
    cout << "Monetary damage: " << incident.getMonetaryDamage() << endl;
    cout << "Priority score:  " << incident.getPriorityScore() << endl;
}

// Case 1: asks for an incident ID and prints all of its stats
void searchIncidentMenu(const HashTable& table)
{
    int id = readInt("Enter incident ID to search: ");
    Incident incident = table.searchIncident(id);

    // searchIncident returns an id of -1 and prints its own message when nothing matches
    if (incident.getId() == -1)
    {
        return;
    }

    printIncident(incident);
}

// Case 2: looks up an incident, updates one property, and saves it back.
// Editing a property never recalculates the priority score, so the heap order stays valid.
void editIncidentMenu(HashTable& table)
{
    int id = readInt("Enter incident ID to edit: ");
    Incident incident = table.searchIncident(id);

    // searchIncident returns an id of -1 and prints its own message when nothing matches
    if (incident.getId() == -1)
    {
        return;
    }

    printIncident(incident);

    cout << "\nWhich property would you like to update?" << endl;
    cout << "1. Location" << endl;
    cout << "2. Event type" << endl;
    cout << "3. Fatalities" << endl;
    cout << "4. Injuries" << endl;
    cout << "5. Monetary damage" << endl;
    int property = readInt("Select a property: ");

    switch (property)
    {
    case 1:
        incident.setLocation(readUpper("New location: "));
        break;
    case 2:
        incident.setEventType(readLine("New event type: "));
        break;
    case 3:
        incident.setFatalities(readInt("New fatalities: "));
        break;
    case 4:
        incident.setInjuries(readInt("New injuries: "));
        break;
    case 5:
        incident.setMonetaryDamage(readInt("New monetary damage: "));
        break;
    default:
        cout << "Invalid property. No changes made." << endl;
        return;
    }

    // Write the edited copy back into the hash table
    table.updateIncident(incident);

    cout << "\nValue changed successfully." << endl;
    cout << "Note: the priority score was NOT changed by this edit." << endl;
}

// Case 4: dispatches the nearest available team to the single highest priority incident.
// the incident leaves the queue only if a team is sent.
void dispatchMenu(MaxHeap& heap, HashTable& table, ResponderTracker& tracker, const AdjacencyGraph& graph)
{
    // Nothing waiting
    if (heap.isEmpty())
    {
        cout << "No incidents waiting for dispatch." << endl;
        return;
    }

    // Check if a team is available before looking at incidents
    bool anyAvailable = false;
    for (const string& name : tracker.getTeamNames())
    {
        if (tracker.getTeam(name).getStatus() == "Available")
        {
            anyAvailable = true;
            break;
        }
    }
    if (!anyAvailable)
    {
        cout << "All teams are currently dispatched. Release a team before dispatching." << endl;
        return;
    }

    // Peek the highest priority incident
    int incidentId = heap.getHighestPriority();
    Incident incident = table.searchIncident(incidentId);
    string county = incident.getLocation();

    // Record starting location of teams so we can print the route they took to the incident
    unordered_map<string, string> startLocations;
    for (const string& name : tracker.getTeamNames())
    {
        startLocations[name] = tracker.getTeam(name).getLocation();
    }

    // Run Dijkstra from each available team, pick the nearest, and update its status + location
    string team = tracker.dispatchNearest(graph, county);
    if (team.empty())
    {
        cout << "No available team can reach " << county << ". Incident stays in the queue." << endl;
        return;
    }

    // A team claimed the incident, so it leaves the heap and the hash table
    heap.dispatchIncident();
    table.removeIncident(incidentId);

    // Print the team and the path it took (from its starting county to the incident)
    cout << "\nDispatched team " << team << " to incident " << incidentId
        << " (" << incident.getEventType() << " in " << county
        << ", priority " << incident.getPriorityScore() << ")" << endl;
    PathResult route = graph.shortestPath(startLocations[team], county);
    printRoute(startLocations[team], county, route);
}

// Case 6: asks user which team to release and marks it Available again so it can be dispatched
// The team keeps its current location, only its status changes
void releaseTeamMenu(ResponderTracker& tracker)
{
    string name = readUpper("Which team to release? (A, B, C, D): ");

    if (!tracker.hasTeam(name))
    {
        cout << "No team named " << name << ". Choose A, B, C, or D." << endl;
        return;
    }

    // Already free, so there is nothing to release
    if (tracker.getTeam(name).getStatus() == "Available")
    {
        cout << "Team " << name << " is already available." << endl;
        return;
    }

    tracker.updateStatus(name, "Available");
    cout << "Team " << name << " has been released and is now available." << endl;
}

// Case 7: opens or closes the road between two counties and confirms the new state
void simulateRoadMenu(AdjacencyGraph& graph)
{
    string from = readUpper("First county: ");
    string to = readUpper("Second county: ");

    // check if road exists between the two counties
    if (!graph.hasRoad(from, to))
    {
        cout << "There is no road between " << from << " and " << to << "." << endl;
        return;
    }

    cout << "\n1. Open road" << endl;
    cout << "2. Close road" << endl;
    int action = readInt("Select an action: ");

    switch (action)
    {
    case 1:
        graph.openRoad(from, to);
        cout << "Road " << from << " <-> " << to << " is now open." << endl;
        break;
    case 2:
        graph.closeRoad(from, to);
        cout << "Road " << from << " <-> " << to << " is now closed." << endl;
        break;
    default:
        cout << "Invalid action. No changes made." << endl;
        break;
    }
}

// Case 8: removes an incident from both the heap and the hash table by ID
void removeIncidentMenu(MaxHeap& heap, HashTable& table)
{
    int id = readInt("Enter incident ID to remove: ");

    // Confirm it exists first
    Incident incident = table.searchIncident(id);
    if (incident.getId() == -1)
    {
        cout << "Removal failed: no incident with ID " << id << "." << endl;
        return;
    }

    // Remove from both heap and hash table
    heap.removeIncident(id);
    table.removeIncident(id);

    cout << "Incident " << id << " removed successfully." << endl;
}

// Prints the list of menu options
void printMenu()
{
    cout << "\n===== Disaster Response Menu =====" << endl;
    cout << "1. Search incident" << endl;
    cout << "2. Edit incident" << endl;
    cout << "3. Get priority incident" << endl;
    cout << "4. Dispatch" << endl;
    cout << "5. Check team statuses" << endl;
    cout << "6. Release team" << endl;
    cout << "7. Simulate road status" << endl;
    cout << "8. Remove incident" << endl;
    cout << "0. Exit" << endl;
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

    // 4. Menu loop: runs until the user picks 0
    bool running = true;
    while (running)
    {
        printMenu();
        int choice = readInt("Select an option: ");

        switch (choice)
        {
        case 1: // Search incident
            searchIncidentMenu(incidentTable);
            break;
        case 2: // Edit incident
            editIncidentMenu(incidentTable);
            break;
        case 3: // Get priority incident
        {
            // getHighestPriority prints its own message and returns -1 when the heap is empty
            int topId = incidentHeap.getHighestPriority();
            if (topId != -1)
            {
                cout << "Highest priority incident ID: " << topId << endl;
            }
            break;
        }
        case 4: // Dispatch
            dispatchMenu(incidentHeap, incidentTable, tracker, graph);
            break;
        case 5: // Check team statuses
            printTeams(tracker);
            break;
        case 6: // Release team
            releaseTeamMenu(tracker);
            break;
        case 7: // Simulate road status
            simulateRoadMenu(graph);
            break;
        case 8: // Remove incident
            removeIncidentMenu(incidentHeap, incidentTable);
            break;
        case 0:
            running = false;
            cout << "Exiting." << endl;
            break;
        default:
            cout << "Invalid option. Choose 0-8." << endl;
            break;
        }
    }

    return 0;
}

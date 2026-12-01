// DisasterResponseAllocation.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "Incident.h"
#include "UnsortedList.h"
#include "MaxHeap.h"
#include "HashTable.h"
using namespace std;

int main()
{
    /* Tests for hash table
    HashTable table(5);

    // Test insertion and collisions
    table.addIncident(Incident(1, "Flood", "Michigan", 0, 5, 6));
    table.addIncident(Incident(6, "Tornado", "Ohio", 3, 12, 9));
    table.addIncident(Incident(3, "Wildfire", "California", 5, 10, 10));

    cout << "Table size: " << table.size() << endl;

    // Test duplicate insertion
    table.addIncident(Incident(1, "Flood", "Michigan", 0, 5, 6));
    cout << "Size after duplicate: " << table.size() << endl;

    // Test searching
    Incident found = table.searchIncident(6);
    cout << "Found: " << found.getEventType() << endl;
    cout << "Priority: " << found.getPriorityScore() << endl;

    // Test updating
    found.setPriorityScore(150);
    found.setStatus("Dispatched");
    table.updateIncident(found);

    cout << "Updated priority: "
        << table.searchIncident(6).getPriorityScore() << endl;
    cout << "Updated status: "
        << table.searchIncident(6).getStatus() << endl;

    // Test removal
    table.removeIncident(6);
    cout << "Size after removal: " << table.size() << endl;

    // Test unsuccessful search
    table.searchIncident(6);

    // Verify other incident in same bucket still exists
    cout << "Remaining collision: "
        << table.searchIncident(1).getEventType() << endl;

    // Test empty table
    table.removeIncident(1);
    table.removeIncident(3);

    cout << "Final size: " << table.size() << endl;
    cout << "Table empty: " << boolalpha << table.isEmpty() << endl;

    return 0;
    */
}
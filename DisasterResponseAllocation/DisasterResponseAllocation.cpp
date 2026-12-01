// DisasterResponseAllocation.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include "Incident.h"
#include "UnsortedList.h"
#include "MaxHeap.h"
#include "HashTable.h"
#include "StormDataCSVImporter.h"
using namespace std;

int main()
{
    MaxHeap heap;
    HashTable hashTable;
    StormDataCSVImporter importer;

    importer.importCSV("StormEvents_details-ftp_v1.0_d2019_c20261119.csv", heap, hashTable);

    cout << "Heap size: " << heap.size() << endl;
    cout << "HashTable size: " << hashTable.size() << endl;

    cin.get();
    return 0;
}
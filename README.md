# DisasterResponseAllocation
Disaster Response Allocation CLI for CIS350

A program made 100% using C++ that works to simulate disaster response teams using data for Michigan. It prioritizes incidents, manages response teams, and checks road connectivity and manages road routes.

# Data Structures
MaxHeap - Prioritizes incidents. \
HashTable - Stores incidents for searching, insertion, and deletion. \
UnsortedList - Comparison data structure for incident storing, searching, insertion, and deletion. \
AdjacencyGraph - Stores roadway graph as an adjacency list.

# Datasets
All datasets are accessible through their respective CSV files in the repository.

NOAA Storm Event Database - Holds historical weather events that get turned into incident objects. \
Road network CSV - Synthesized data set that holds highway connections and distances between Michigan counties. \
Benchmark CSV - Synthesized data set that holds made up weather events that get turned into incident objects for benchmarking.

# Run Instructions
Instructions are created for Visual Studio for Windows with C++ development package installed.

1. Downloaded repository and open DisasterResponseAllocation.slnx
2. Ensure that CSV files are in the same directory as program .cpp and .h files
3. Run application in debug mode.

All datasets are automatically opened and preprocessed when the program is running and in need of them.

# Sample input and output
Beyond the screenshots below, more results and figures can be found and in repository.

# Report
If you would like a in-depth report about problem statements, design choices, implementations, complexities, benchmarks, and more, a "report.pdf" is attached in the repository to be viewed.

# Contributions
Zackary Nosakowski \
Hassan Amin

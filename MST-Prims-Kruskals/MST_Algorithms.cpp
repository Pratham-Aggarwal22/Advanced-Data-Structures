#include <iostream> 
#include <vector>   
#include <climits>  
#include <sstream>  
#include <algorithm> 
using namespace std;  

const int INF = INT_MAX;  // Define infinity as the maximum value for integers

// Function to print the adjacency matrix
void printMatrix(const vector<vector<int>>& matrix, const string& label) {
    cout << label << ":\n";
    for (const auto& row : matrix) {
        for (int val : row) {
            if (val == INF) {
                cout << "INF ";
            }
            else {
                cout << val << " ";
            }
        }
        cout << endl;
    }
    cout << endl;
}

// Function to find the vertex with the minimum key value (Prim's algorithm)
int minKey(const vector<int>& key, const vector<bool>& mstSet) {
    int min = INF, min_index;

    for (size_t v = 0; v < key.size(); ++v) {
        if (!mstSet[v] && key[v] < min) {
            min = key[v];
            min_index = v;
        }
    }

    return min_index;
}

// Prim's algorithm to find a minimal spanning tree
void primsMST(int V, int startVertex, const vector<vector<int>>& graph) {
    vector<int> parent(V, -1);  // Initialize parent array with -1
    vector<int> key(V, INF);     // Initialize key array with infinity
    vector<bool> mstSet(V, false);  // Initialize MST inclusion status as false

    key[startVertex] = 0;  // Set the key value of the starting vertex to 0

    for (int count = 0; count < V - 1; ++count) {
        int u = minKey(key, mstSet);  // Select the minimum key vertex not yet included in MST

        mstSet[u] = true;  // Include the selected vertex in MST

        for (int v = 0; v < V; ++v) {
            if (graph[u][v] && !mstSet[v] && graph[u][v] < key[v]) {
                parent[v] = u;
                key[v] = graph[u][v];  // Update key values of adjacent vertices
            }
        }
    }

    // Build the minimal spanning tree matrix
    vector<vector<int>> mstMatrix(V, vector<int>(V, INF));
    for (int i = 1; i < V; ++i) {
        mstMatrix[parent[i]][i] = graph[parent[i]][i];
        mstMatrix[i][parent[i]] = graph[i][parent[i]];
    }

    // Print the matrices
    printMatrix(graph, "Original Graph");
    printMatrix(mstMatrix, "Minimal Spanning Tree (Prim's Algorithm)");
}

// Kruskal's algorithm to find a minimal spanning tree
vector<vector<int>> kruskalMST(int V, const vector<vector<int>>& graph) {
    vector<vector<int>> mstMatrix(V, vector<int>(V, INF));  // Initialize MST matrix with infinity
    vector<pair<int, pair<int, int>>> edges;  // Create a vector to store edges

    // Store all edges in a vector
    for (int i = 0; i < V; ++i) {
        for (int j = 0; j < V; ++j) {
            if (graph[i][j] != INF) {
                edges.push_back({ graph[i][j], {i, j} });
            }
        }
    }

    // Sort edges in non-decreasing order of weight
    sort(edges.begin(), edges.end(), [](const auto& a, const auto& b) {
        return a.first < b.first;
        });

    // Create a parent array to keep track of disjoint sets
    vector<int> parent(V);
    for (int i = 0; i < V; ++i) {
        parent[i] = i;
    }

    // Iterate through each edge in the vector using a standard for loop
    for (auto it = edges.begin(); it != edges.end(); ++it) {
        // Extract weight, u, and v from the current iterator
        int weight = it->first;
        int u = it->second.first;
        int v = it->second.second;

        // Find the set containing vertex u in the disjoint sets
        int set_u = find(parent.begin(), parent.end(), u) - parent.begin();

        // Find the set containing vertex v in the disjoint sets
        int set_v = find(parent.begin(), parent.end(), v) - parent.begin();

        // Check if adding this edge creates a cycle in the MST
        if (set_u != set_v) {
            // Add the edge to the MST matrix
            mstMatrix[u][v] = weight;
            mstMatrix[v][u] = weight;

            // Update the disjoint sets by merging the sets containing u and v
            replace(parent.begin(), parent.end(), set_u, set_v);
        }
    }

    // Return the resulting minimal spanning tree matrix
    return mstMatrix;

}
int main() {
    int V, startVertex;

    // Input the number of vertices
    cout << "Enter the number of vertices: ";
    cin >> V;

    // Input the starting vertex
    cout << "Enter the index of the starting vertex (0 to " << V - 1 << "): ";
    cin >> startVertex;

    // Input the adjacency matrix
    vector<vector<int>> graph(V, vector<int>(V));
    cout << "Enter the adjacency matrix line by line (use 'INF' for infinity):\n";
    for (int i = 0; i < V; ++i) {
        for (int j = 0; j < V; ++j) {
            string input;
            cin >> input;
            if (input == "INF") {
                graph[i][j] = INF;
            }
            else {
                istringstream iss(input);
                if (!(iss >> graph[i][j])) {
                    cout << "Invalid input. Please enter a valid integer or 'INF' for infinity.\n";
                }
            }
        }
    }
    cout << "\n";

    // Run Prim's algorithm
    primsMST(V, startVertex, graph);

    // Run Kruskal's algorithm
    vector<vector<int>> mstMatrix = kruskalMST(V, graph);

    // Print the Kruskal's minimal spanning tree matrix
    printMatrix(mstMatrix, "Minimal Spanning Tree (Kruskal's Algorithm)");

    return 0;
}

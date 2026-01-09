#include <iostream>
#include <vector>

using namespace std;

const int INF = 1e9;

void bellmanFord(int** G, int E, int V, int s) {
    // distance_list denote the array to store the distance from the source to rest of the vertex
    int* distance_list = new int[V];

    // Initialize distances
    for (int i = 0; i < V; i++) {
        distance_list[i] = INF;
    }
    distance_list[s] = 0;

    // Iterate V-1 times
    for (int i = 0; i < V - 1; i++) {
        for (int j = 0; j < E; j++) {
            int v1 = G[j][0], w = G[j][2], v2 = G[j][1];
            if (distance_list[v1] != INF && distance_list[v1] + w < distance_list[v2]) {
                distance_list[v2] = distance_list[v1] + w;
            }
        }
    }

    // Check for negative weight cycles
    for (int j = 0; j < E; j++) {
        int v1 = G[j][0], w = G[j][2], v2 = G[j][1];
        if (distance_list[v1] != INF && distance_list[v1] + w < distance_list[v2]) {
            cout << "Graph contains negative weight cycle. Cannot find shortest distances.\n";
            delete[] distance_list; // Release allocated memory
            return;
        }
    }

    // Print the shortest distance from source to rest of the vertices
    cout << "Vertex\t\tDistance from source vertex\n";
    for (int i = 0; i < V; i++) {
        cout << i << "\t\t" << distance_list[i] << "\n";
    }

    // Release allocated memory
    delete[] distance_list;
}

int main() {
    // Input: number of vertices, number of edges, source vertex, and array of edges
    int V, E, s;
    cout << "Enter the number of vertices, edges, source vertex: ";
    cin >> V >> E >> s;

    // Allocate memory for the array of edges
    int** G = new int* [E];
    for (int i = 0; i < E; i++) {
        G[i] = new int[3];
    }

    // Input the edges
    cout << "Enter the edges (v1 v2 w): ";
    for (int i = 0; i < E; i++) {
        cin >> G[i][0] >> G[i][1] >> G[i][2];
    }

    // Call the Bellman Ford algorithm function
    bellmanFord(G, E, V, s);

    // Release allocated memory
    for (int i = 0; i < E; i++) {
        delete[] G[i];
    }
    delete[] G;

    return 0;
}



#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

class Graph {

    int vertices;
    vector<vector<int>> adj;

public:

    Graph(int v) {
        vertices = v;
        adj.resize(v);
    }

    // Add edge
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u); // Undirected graph
    }

    // DFS Utility
    void parallelDFSUtil(int node, vector<bool>& visited) {

        visited[node] = true;

        cout << node << " ";

        #pragma omp parallel for
        for (int i = 0; i < adj[node].size(); i++) {

            int neighbor = adj[node][i];

            if (!visited[neighbor]) {

                #pragma omp critical
                {
                    if (!visited[neighbor]) {
                        parallelDFSUtil(neighbor, visited);
                    }
                }
            }
        }
    }

    // Parallel DFS
    void parallelDFS(int start) {

        vector<bool> visited(vertices, false);

        cout << "\nParallel DFS Traversal: ";

        parallelDFSUtil(start, visited);

        cout << endl;
    }
};

int main() {

    int vertices, edges;

    cout << "Enter number of vertices: ";
    cin >> vertices;

    cout << "Enter number of edges: ";
    cin >> edges;

    Graph g(vertices);

    cout << "\nEnter edges (u v):\n";

    for (int i = 0; i < edges; i++) {

        int u, v;
        cin >> u >> v;

        g.addEdge(u, v);
    }

    int start;

    cout << "\nEnter starting vertex: ";
    cin >> start;

    g.parallelDFS(start);

    return 0;
}
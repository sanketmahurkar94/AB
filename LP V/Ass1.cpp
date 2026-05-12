#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <omp.h>

using namespace std;

class Graph {
    int V;
    vector<vector<int>> adj;

public:

    // Constructor
    Graph(int vertices) {
        V = vertices;
        adj.resize(V);
    }

    // Add edge
    void addEdge(int u, int v) {
        adj[u].push_back(v);
        adj[v].push_back(u);   // Undirected graph
    }

    // Parallel BFS
    void parallelBFS(int start) {

        vector<bool> visited(V, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "\nParallel BFS Traversal: ";

        while (!q.empty()) {

            int node = q.front();
            q.pop();

            cout << node << " ";

            // Parallel loop
            #pragma omp parallel for
            for (int i = 0; i < adj[node].size(); i++) {

                int neighbor = adj[node][i];

                if (!visited[neighbor]) {

                    #pragma omp critical
                    {
                        if (!visited[neighbor]) {
                            visited[neighbor] = true;
                            q.push(neighbor);
                        }
                    }
                }
            }
        }

        cout << endl;
    }

    // Parallel DFS
    void parallelDFS(int start) {

        vector<bool> visited(V, false);
        stack<int> st;

        st.push(start);

        cout << "\nParallel DFS Traversal: ";

        while (!st.empty()) {

            int node = st.top();
            st.pop();

            if (!visited[node]) {

                visited[node] = true;

                cout << node << " ";

                // Parallel loop
                #pragma omp parallel for
                for (int i = 0; i < adj[node].size(); i++) {

                    int neighbor = adj[node][i];

                    if (!visited[neighbor]) {

                        #pragma omp critical
                        {
                            st.push(neighbor);
                        }
                    }
                }
            }
        }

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

    // BFS
    g.parallelBFS(start);

    // DFS
    g.parallelDFS(start);

    return 0;
}
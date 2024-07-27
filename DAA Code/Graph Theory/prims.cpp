#include <iostream>
#include <vector>
#include <queue>
#include <tuple>
#include <climits>

using namespace std;

class Graph {
private:
    int n; // Number of vertices
    vector<vector<pair<int, int>>> adj; // Adjacency list {neighbor, weight}

public:
    // Constructor
    Graph(int n) : n(n), adj(n) {}

    // Add an edge to the graph
    void addEdge(int u, int v, int weight) {
        adj[u - 1].emplace_back(v - 1, weight); // Convert to 0-based indexing
        adj[v - 1].emplace_back(u - 1, weight); // Add edge both ways
    }

    // Prim's algorithm to find the MST
    void primMST() {
        vector<bool> inMST(n, false); // To track vertices included in MST
        vector<int> key(n, INT_MAX); // To store the minimum weight edge for each vertex
        vector<int> parent(n, -1);   // To store the MST structure

        // Min-heap to pick the edge with the smallest weight
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq; // {weight, vertex}

        // Start with vertex 0
        key[0] = 0;
        pq.emplace(0, 0);

        while (!pq.empty()) {
            int u = pq.top().second;
            pq.pop();

            if (inMST[u]) continue; // Skip if already included in MST

            inMST[u] = true;

            // Process all neighbors of u
            for (const auto &neighbor : adj[u]) {
                int v = neighbor.first;
                int weight = neighbor.second;

                // If v is not in MST and weight is smaller than current key[v]
                if (!inMST[v] && weight < key[v]) {
                    key[v] = weight;
                    pq.emplace(weight, v);
                    parent[v] = u;
                }
            }
        }

        // Print the MST
        cout << "Edges in the MST:\n";
        int mst_weight = 0;
        for (int i = 1; i < n; i++) {
            if (parent[i] != -1) {
                cout << parent[i] + 1 << " - " << i + 1 << " : " << key[i] << "\n"; // Convert to 1-based indexing
                mst_weight += key[i];
            }
        }
        cout << "Total weight of MST: " << mst_weight << "\n";
    }
};

int main() {
    int n = 5; // Number of vertices
    Graph graph(n);

    // Add edges to the graph
    graph.addEdge(1, 2, 10);
    graph.addEdge(1, 3, 30);
    graph.addEdge(1, 4, 50);
    graph.addEdge(2, 3, 40);
    graph.addEdge(2, 4, 60);
    graph.addEdge(3, 4, 20);
    graph.addEdge(3, 5, 70);
    graph.addEdge(4, 5, 80);

    // Find the MST using Prim's algorithm
    graph.primMST();

    return 0;
}

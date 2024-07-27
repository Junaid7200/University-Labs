#include <iostream>
#include <vector>
#include <tuple>
#include <algorithm>

using namespace std;

// Class to represent the graph
class Graph {
private:
    int n; // Number of vertices
    vector<tuple<int, int, int>> edges; // {weight, u, v}

    // Function to find the parent of a node (with path compression)
    int findParent(int node, vector<int> &parent) {
        if (node != parent[node]) {
            parent[node] = findParent(parent[node], parent);
        }
        return parent[node];
    }

    // Function to union two sets
    void unionSets(int u, int v, vector<int> &parent, vector<int> &rank) {
        int rootU = findParent(u, parent);
        int rootV = findParent(v, parent);

        if (rootU != rootV) {
            if (rank[rootU] > rank[rootV]) {
                parent[rootV] = rootU;
            } else if (rank[rootU] < rank[rootV]) {
                parent[rootU] = rootV;
            } else {
                parent[rootV] = rootU;
                rank[rootU]++;
            }
        }
    }

public:
    // Constructor
    Graph(int n) : n(n) {}

    // Add an edge to the graph
    void addEdge(int u, int v, int weight) {
        edges.emplace_back(weight, u - 1, v - 1); // Convert to 0-based indexing
    }

    // Kruskal's algorithm to find the MST
    void kruskalMST() {
        // Sort edges by weight
        sort(edges.begin(), edges.end());

        vector<int> parent(n), rank(n, 0);

        // Initialize disjoint set
        for (int i = 0; i < n; i++) {
            parent[i] = i;
        }

        vector<tuple<int, int, int>> mst; // To store MST edges
        int mst_weight = 0;

        for (const auto &edge : edges) {
            int weight = get<0>(edge);
            int u = get<1>(edge);
            int v = get<2>(edge);

            int rootU = findParent(u, parent);
            int rootV = findParent(v, parent);

            if (rootU != rootV) {
                // Include the edge in the MST
                mst.emplace_back(weight, u, v);
                mst_weight += weight;

                // Union the sets
                unionSets(u, v, parent, rank);
            }
        }

        // Print the MST
        cout << "Edges in the MST:\n";
        for (const auto &edge : mst) {
            int weight = get<0>(edge);
            int u = get<1>(edge);
            int v = get<2>(edge);
            cout << u + 1 << " - " << v + 1 << " : " << weight << "\n"; // Convert to 1-based indexing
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

    // Find the MST using Kruskal's algorithm
    graph.kruskalMST();

    return 0;
}

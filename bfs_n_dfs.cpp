#include <iostream>
#include <vector>
#include <queue>
#include <stack>
using namespace std;

class Graph {
    int V;
    vector<vector<int>> adj; // Adjacency list using vectors (no manual new/delete)
    bool directed;

public:
    Graph(int v, bool isDirected = false)
        : V(v), adj(v), directed(isDirected) {}

    // Add edge u -> v (and v -> u if undirected)
    void addEdge(int u, int v) {
        if (u < 0 || v < 0 || u >= V || v >= V) return;
        adj[u].push_back(v);
        if (!directed) {
            adj[v].push_back(u);
        }
    }

    // ------------------------------------------------------------
    // 1. BFS (Breadth-First Search) — Level-by-level using a Queue
    // ------------------------------------------------------------
    void BFS(int start) {
        if (start < 0 || start >= V) return;

        vector<bool> visited(V, false); // Tracks visited nodes to avoid cycles
        queue<int> q;

        visited[start] = true; // Mark visited BEFORE pushing so it isn't queued twice
        q.push(start);

        cout << "BFS from " << start << ": ";
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            cout << curr << " ";

            for (int nbr : adj[curr]) {
                if (!visited[nbr]) {
                    visited[nbr] = true; // Mark immediately when discovered
                    q.push(nbr);
                }
            }
        }
        cout << "\n";
    }

    // ------------------------------------------------------------
    // 2. DFS (Recursive) — Goes deep down each branch
    // ------------------------------------------------------------
    void DFSUtil(int curr, vector<bool>& visited) {
        visited[curr] = true; // Mark current node visited on entry
        cout << curr << " ";

        for (int nbr : adj[curr]) {
            if (!visited[nbr]) {
                DFSUtil(nbr, visited); // Recurse into unvisited neighbor
            }
        }
    }

    // DFS starting from a single source node
    void DFS(int start) {
        if (start < 0 || start >= V) return;

        vector<bool> visited(V, false);
        cout << "DFS (Recursive) from " << start << ": ";
        DFSUtil(start, visited);
        cout << "\n";
    }

    // DFS covering ALL disconnected components
    void DFSAll() {
        vector<bool> visited(V, false);
        cout << "DFS (All Components): ";
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                DFSUtil(i, visited); // Starts a new DFS for each unvisited component
            }
        }
        cout << "\n";
    }

    // ------------------------------------------------------------
    // 3. DFS (Iterative) — Uses an explicit std::stack
    // ------------------------------------------------------------
    void DFSIterative(int start) {
        if (start < 0 || start >= V) return;

        vector<bool> visited(V, false);
        stack<int> st;
        st.push(start);

        cout << "DFS (Iterative) from " << start << ": ";
        while (!st.empty()) {
            int curr = st.top();
            st.pop();

            if (visited[curr]) continue; // Skip if already processed via another path
            visited[curr] = true;
            cout << curr << " ";

            // Push in reverse order so neighbors are popped left-to-right
            for (int i = (int)adj[curr].size() - 1; i >= 0; i--) {
                int nbr = adj[curr][i];
                if (!visited[nbr]) {
                    st.push(nbr);
                }
            }
        }
        cout << "\n";
    }
};

int main() {
    Graph g(6, false); // 6 vertices (0..5), undirected

    // Component 1: 0-1-2-3-4
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);

    // Component 2: isolated vertex 5 (to test DFSAll)

    g.BFS(0);
    g.DFS(0);
    g.DFSIterative(0);
    g.DFSAll();

    return 0;
}

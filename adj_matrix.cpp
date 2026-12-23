#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class GraphMatrix {
    int V;
    vector<vector<int>> mat;
    bool directed;

public:
    GraphMatrix(int v, bool isDirected = false)
        : V(v), mat(v, vector<int>(v, 0)), directed(isDirected) {}

    // Add edge (supports optional weight, defaults to 1)
    void addEdge(int u, int v, int w = 1) {
        if (u < 0 || v < 0 || u >= V || v >= V) return;
        mat[u][v] = w;
        if (!directed) {
            mat[v][u] = w;
        }
    }

    // Delete edge
    void deleteEdge(int u, int v) {
        if (u < 0 || v < 0 || u >= V || v >= V) return;
        mat[u][v] = 0;
        if (!directed) {
            mat[v][u] = 0;
        }
    }

    // Insert a new vertex
    void addVertex() {
        for (auto& row : mat) {
            row.push_back(0);
        }
        mat.push_back(vector<int>(V + 1, 0));
        V++;
    }

    // Delete a vertex
    void deleteVertex(int target) {
        if (target < 0 || target >= V) return;
        mat.erase(mat.begin() + target);
        for (auto& row : mat) {
            row.erase(row.begin() + target);
        }
        V--;
    }

    // Print adjacency matrix
    void print() {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                cout << mat[i][j] << " ";
            }
            cout << "\n";
        }
    }

    // BFS from source
    void BFS(int start) {
        if (start < 0 || start >= V) return;
        vector<bool> visited(V, false);
        queue<int> q;

        visited[start] = true;
        q.push(start);

        cout << "BFS from " << start << ": ";
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            cout << curr << " ";

            for (int i = 0; i < V; i++) {
                if (mat[curr][i] != 0 && !visited[i]) {
                    visited[i] = true;
                    q.push(i);
                }
            }
        }
        cout << "\n";
    }

    // Recursive DFS helper
    void DFSUtil(int curr, vector<bool>& visited) {
        visited[curr] = true;
        cout << curr << " ";

        for (int i = 0; i < V; i++) {
            if (mat[curr][i] != 0 && !visited[i]) {
                DFSUtil(i, visited);
            }
        }
    }

    // DFS from source
    void DFS(int start) {
        if (start < 0 || start >= V) return;
        vector<bool> visited(V, false);
        cout << "DFS from " << start << ": ";
        DFSUtil(start, visited);
        cout << "\n";
    }

    // DFS covering disconnected components
    void DFSAll() {
        vector<bool> visited(V, false);
        cout << "DFS (all components): ";
        for (int i = 0; i < V; i++) {
            if (!visited[i]) {
                DFSUtil(i, visited);
            }
        }
        cout << "\n";
    }
};

int main() {
    GraphMatrix g(5, false); // 5 vertices, undirected
    g.addEdge(0, 1);
    g.addEdge(0, 2);
    g.addEdge(1, 2);
    g.addEdge(1, 3);
    g.addEdge(2, 4);
    g.addEdge(3, 4);

    g.print();
    g.BFS(0);
    g.DFS(0);
    g.DFSAll();

    g.deleteEdge(1, 3);
    g.addVertex();
    g.addEdge(4, 5);
    g.deleteVertex(2);
    cout << "\nAfter mutations:\n";
    g.print();
    return 0;
}

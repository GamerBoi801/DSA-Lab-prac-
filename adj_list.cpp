#include <bits/stdc++.h>
#include <queue>
using namespace std;

/*   vertex - is circle with number
     edge- is path b/w 2 vertex
*/

class node {
    int vert; // num of vertices in the graph 
    vector<int>* adj;
    bool directed;

    public:
        node (int v, bool is_directed= false) {
            vert = v;
            directed = is_directed;
            adj = new vector<int>[v];
        }

        ~node() {
            delete [] adj;
        }

        // add an edge (u-> v and v-> if undirected)
        void add_edge(int u, int v) {
            // ignoring invlaid vertex
            if (u < 0 || v < 0 || u >= vert || v >= vert) return ;
            adj[u].push_back(v);
            if (!directed) adj[v].push_back(u);
        }

        void delete_edge(int u, int v) {
            if (u < 0 || v < 0 || u >= vert || v >= vert) return ;
            adj[u].erase(remove(adj[u].begin(), adj[u].end(), v), adj[u].end());
            if (!directed) {
                adj[v].erase(remove(adj[v].begin(), adj[v].end(), u), adj[v].end());
            }
        }

        
        // inset new vertex (V increases by 1)
        void add_vertex() {
            vector<int>* new_adj = new vector<int>[vert+1]; // V+1 x V+1 array of adj matrix
            for(int i = 0 ; i < vert; i++) {
                new_adj[i] = adj[i]; // copy eacgh vertex neighbor
            }
            delete [] adj; // free old_adj
            adj = new_adj;
            vert++;
        }

        // del vertex (removes its edges, and shifts the higher indices down)
        void del_vertex(int target) {
            if (target < 0 || target >= vert) return; // ignore if target not in range

            // allcoate a small V-1 x V-1 arr
            vector<int>* new_adj = new vector<int>[vert-1];
            
            // ix tracker for new array
            int ni = 0;

            for(int i = 0; i < vert; i++) {
                if (i == target) continue; // skip vertex being del
                for(int nbr : adj[i]) { // loop thru each neigbour 
                    if (nbr == target) continue; // edges poitning to del vertex
                    // adding neighbor to new list, dec ix by 1 if > target
                    new_adj[ni].push_back(nbr > target ? nbr - 1 : nbr);
                }
                // move to next slot in adj list
                ni++;
            }
            delete [] adj;

            adj = new_adj;
            vert--;
        }

        // pritn adj list
        void print() {
            // loop from o to v-1
            for(int i = 0 ;i < vert ; i++) {
                cout << i << ": ";
                // pritn all neighs
                for(int nbr: adj[i]) cout << nbr << " ";
                cout << endl;
            }
        }

        // bfs traversal 

        void bfs(int start) {
            // exit if start is invalid 
            if (start < 0 || start >= vert) return;
            // track each visited vertex ini to false
            vector<bool> visited(vert, false);

            // queto manage vertices to vist in FIFO order
            queue<int> q;

            visited[start] = true;
            q.push(start);

            // pritn traversal order
            cout << "BFS from  " << start <<": ";

            // continue unti there r no more vertices in the queue
            while(!q.empty()) {
                // get front vertex
                int curr = q.front();
                
                // remvoe front vertex
                q.pop();
                // pritn current vertex
                cout << curr << " ";

                // iter thry all nbs  of curr vertex
                for(int nbr : adj[curr]) {
                    // if neihbor nto there then 
                    if (!visited[nbr]) {
                        // mark neighbour as bisited 
                         visited[nbr]  = true;
                         q.push(nbr); // eneque for future visits
                    }
                }
            }
            cout << endl;
        }

        // recur helper for DFS
        void dfs_util(int curr, vector<bool>& visited) {
            // mark curr vertex as visited
            visited[curr] = true;

            // print current vertex
            cout << curr << " ";
            
            // iter thryu all neighbors of curr vertex 
            for(int nbr: adj[curr]) {
                // if neighbor not visited 
                if (!visited[nbr]) {
                    dfs_util(nbr, visited);
                }
            }
        }
        

        // DFS fom a single src vertex
        void dfs(int start) {
            // exit if start is invalid 
            if(start < 0 || start >= vert) return ;

            // track visited vertices, ini to false
            vector<bool> visited(vert, false);
            
            // print traversal header
            cout << "DFS from " << start << ": ";
            
            // start recur dfs from src vertex
            dfs_util(start, visited);

            cout << endl;
        }
        
        // coverign all disconnected components of the graph
        void dfs_all() {
            // track all visited vertices across the entire graph
            vector<bool> visited(vert, false);

            // print trav header
            cout << "DFS (all headers): ";

            // loop thry all vertices to catch univisted components
            for(int i = 0 ; i < vert; i++) {
                // if vertex hath not been visited yet
                if (!visited[i]) dfs_util(i, visited);
            }
            cout << endl;
        }

};

int main() {
    // Create an undirected graph with 5 vertices (indices 0 to 4)
    node g(5, false);
    // Add undirected edge between 0 and 1
    g.add_edge(0, 1);
    // Add undirected edge between 0 and 2
    g.add_edge(0, 2);
    // Add undirected edge between 1 and 2
    g.add_edge(1, 2);
    // Add undirected edge between 1 and 3
    g.add_edge(1, 3);
    // Add undirected edge between 2 and 4
    g.add_edge(2, 4);
    // Add undirected edge between 3 and 4
    g.add_edge(3, 4);

    // Display the initial adjacency list
    g.print();
    // Perform and print BFS starting from vertex 0
    g.bfs(0);
    // Perform and print DFS starting from vertex 0
    g.dfs(0);
    // Perform and print DFS across all connected components
    g.dfs_all();

    // Remove the edge between vertex 1 and vertex 3
    g.delete_edge(1, 3);
    // Add a new vertex (assigned index 5)
    g.add_vertex();
    // Add an edge between vertex 4 and the new vertex 5
    g.add_edge(4, 5);
    // Delete vertex 2 and shift indices 3->2, 4->3, 5->4
    g.del_vertex(2);
    // Print status message
    cout << "\nAfter mutations:\n";
    // Display the updated adjacency list after changes
    g.print();
    // Return 0 to indicate successful program execution
    return 0;
}


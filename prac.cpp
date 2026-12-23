#include <bits/stdc++.h>
using namespace std;

class node {
    int vert; // num of verties
    vector<int> *adj;
    // since alr un
    // direct meaning 2 way

 public:
    node(int v) {
        vert = v;
        adj = new vector<int>[vert]; // vert len vector of in
    }

    ~node() {
        delete [] adj;
    }

    // adding a new node 
    void add_edge(int u, int v) {
        if (u < 0 || v < 0 || u >= vert || v >= vert) return ;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void delete_edge(int u, int v) {
        if (u < 0 || v < 0 || u >= vert || v >= vert) return;
        adj[u].erase(remove(adj[u].begin(), adj[u].end(), v), adj[u].end());
        adj[v].erase(remove(adj[v].begin(), adj[v].end(), u), adj[v].end()); 
    }

    void add_vertex() {
        vector<int>* new_adj = new vector<int>[vert+1];
        for(int i =0 ; i < vert; i++) {
            new_adj[i] = adj[i];
        }
        delete [] adj;
        adj = new_adj;
        vert++;
    }

    void del_vertex(int target) {
        if (target < 0 || target >= vert) return;

        vector<int>* new_adj = new vector<int>[vert-1];
        
        int ni =0; // tracker for new arr

        for(int i = 0 ; i < vert; i++) {
            if (i == target) continue;
            for(int nbr: adj[i]) {
                if (nbr == target) continue;
                new_adj[ni].push_back(nbr > target ? nbr-1 : nbr);
            }
            ni++;
        }
        delete [] adj;
        adj = new_adj;
        vert--;
    }

    void bfs(int start) {
        if (start  < 0 || start >= vert) return;
        queue<int> q;
        vector<bool> visited(vert, false);

        visited[start] = true;
        q.push(start);

        while(!q.empty()) {
            int curr = q.front();
            q.pop();
            cout << curr << " ";

            for(int nbr: adj[curr]) {
                if(!visited[nbr]) {
                    visited[nbr] = true;
                    q.push(nbr);
                }
            }

        }
        cout << endl;
    }

    void dfs(int start) {
        if (start < 0 || start >= vert) return;
        stack<int> st;
        vector<bool> visited(vert, false);

        st.push(start);

        while(!st.empty()) {
            int curr = st.top();
            st.pop();

            if (!visited[curr]) {
                visited[curr] = true;
                cout << curr <<" ";

                for(int nbr: adj[curr]) {
                    if (!visited[nbr]) st.push(nbr);
                }
            }
        }
    }

};

int main() {
    
    return 0;
}

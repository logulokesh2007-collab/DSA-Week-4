#include <iostream>
#include <vector>
#include <queue>
using namespace std;

const int V = 5;

// BFS Traversal
void BFS(vector<int> adj[], int start) {
    bool visited[V] = {false};
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "BFS Traversal: ";

    while (!q.empty()) {
        int node = q.front();
        q.pop();

        cout << node << " ";

        for (int neighbour : adj[node]) {
            if (!visited[neighbour]) {
                visited[neighbour] = true;
                q.push(neighbour);
            }
        }
    }
    cout << endl;
}

// DFS Traversal
void DFSUtil(int node, vector<int> adj[],
             bool visited[]) {
    visited[node] = true;
    cout << node << " ";

    for (int neighbour : adj[node]) {
        if (!visited[neighbour]) {
            DFSUtil(neighbour, adj, visited);
        }
    }
}

void DFS(vector<int> adj[], int start) {
    bool visited[V] = {false};

    cout << "DFS Traversal: ";
    DFSUtil(start, adj, visited);
    cout << endl;
}

int main() {
    vector<int> adj[V];

    // Creating Graph
    adj[0].push_back(1);
    adj[0].push_back(2);
    adj[1].push_back(3);
    adj[1].push_back(4);
    adj[2].push_back(4);

    cout << "Graph Traversal\n";

    BFS(adj, 0);
    DFS(adj, 0);

    return 0;
}
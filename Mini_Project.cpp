#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <string>
#include <algorithm>
using namespace std;

const int V = 5;

string cities[V] = {
    "Chennai",
    "Bangalore",
    "Hyderabad",
    "Coimbatore",
    "Mysore"
};

void findShortestPath(
    vector<pair<int, int>> adj[],
    int source,
    int destination
) {
    vector<int> dist(V, INT_MAX);
    vector<int> parent(V, -1);

    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<pair<int, int>>
    > pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d > dist[u])
            continue;

        for (auto edge : adj[u]) {
            int v = edge.first;
            int weight = edge.second;

            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                pq.push({dist[v], v});
            }
        }
    }

    if (dist[destination] == INT_MAX) {
        cout << "No route available.\n";
        return;
    }

    vector<int> path;

    int current = destination;

    while (current != -1) {
        path.push_back(current);
        current = parent[current];
    }

    reverse(path.begin(), path.end());

    cout << "\nShortest Route: ";

    for (int i = 0; i < path.size(); i++) {
        cout << cities[path[i]];

        if (i != path.size() - 1)
            cout << " -> ";
    }

    cout << "\nTotal Distance: "
         << dist[destination] << " km\n";
}

int main() {
    vector<pair<int, int>> adj[V];

    // Adding roads and distances
    adj[0].push_back({1, 350});
    adj[1].push_back({0, 350});

    adj[0].push_back({2, 630});
    adj[2].push_back({0, 630});

    adj[0].push_back({3, 500});
    adj[3].push_back({0, 500});

    adj[1].push_back({2, 570});
    adj[2].push_back({1, 570});

    adj[1].push_back({4, 150});
    adj[4].push_back({1, 150});

    adj[3].push_back({4, 200});
    adj[4].push_back({3, 200});

    cout << "===== CITY PATH FINDER =====\n";

    cout << "\nAvailable Cities:\n";

    for (int i = 0; i < V; i++) {
        cout << i << ". " << cities[i] << endl;
    }

    int source, destination;

    cout << "\nEnter source city number: ";
    cin >> source;

    cout << "Enter destination city number: ";
    cin >> destination;

    if (source < 0 || source >= V ||
        destination < 0 || destination >= V) {
        cout << "Invalid city number!\n";
        return 0;
    }

    findShortestPath(adj, source, destination);

    return 0;
}
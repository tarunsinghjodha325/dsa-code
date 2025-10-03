// dijkstra_shortest_path.cpp
// Single-source shortest paths on a weighted graph with non-negative edges.
// Usage:
//   g++ -O2 -std=c++17 dijkstra_shortest_path.cpp -o dijkstra
//   ./dijkstra
// Input format:
//   n m
//   u v w    (m lines, 1-indexed nodes, directed edge u->v with weight w >= 0)
//   s        (source vertex, 1..n)
// Output: distances from s to every node (INF if unreachable)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    if (!(cin >> n >> m)) return 0;

    vector<vector<pair<int,long long>>> g(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v; long long w;
        cin >> u >> v >> w;
        // directed graph; for undirected, also push g[v].push_back({u, w});
        g[u].push_back({v, w});
    }

    int s; cin >> s;

    const long long INF = (long long)4e18;
    vector<long long> dist(n + 1, INF);
    vector<char> vis(n + 1, 0);

    // min-heap: (distance, node)
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
    dist[s] = 0; pq.push({0, s});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (vis[u]) continue;
        vis[u] = 1;
        if (d != dist[u]) continue;
        for (auto [v, w] : g[u]) {
            if (w < 0) continue; // guard: Dijkstra needs non-negative weights
            if (dist[v] > d + w) {
                dist[v] = d + w;
                pq.push({dist[v], v});
            }
        }
    }

    // Print distances 1..n
    for (int i = 1; i <= n; ++i) {
        if (i > 1) cout << ' ';
        cout << (dist[i] == INF ? string("INF") : to_string(dist[i]));
    }
    cout << '\n';

    return 0;
}

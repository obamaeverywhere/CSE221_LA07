#include <bits/stdc++.h>
using namespace std;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> u(m), v(m);
    vector<long long> w(m);

    for (int i = 0; i < m; i++) cin >> u[i];
    for (int i = 0; i < m; i++) cin >> v[i];
    for (int i = 0; i < m; i++) cin >> w[i];

    // adj[u] = {v, weight, parity_of_weight}
    vector<vector<pair<int, long long>>> adj(n + 1);
    for (int i = 0; i < m; i++)
        adj[u[i]].push_back({v[i], w[i]});

    // dist[node][parity]: 0=even, 1=odd, 2=no previous edge
    const long long INF = 1e18;
    // We only need parity 0 and 1 for actual states
    // parity 2 is only for the start
    vector<array<long long, 2>> dist(n + 1, {INF, INF});

    // {distance, node, last_parity}
    // last_parity: 0=even, 1=odd, 2=none(start)
    priority_queue<tuple<long long, int, int>,
                   vector<tuple<long long, int, int>>,
                   greater<tuple<long long, int, int>>> pq;

    pq.push({0, 1, 2}); // start at node 1, no last edge

    while (!pq.empty()) {
        auto [d, node, par] = pq.top();
        pq.pop();

        // Check if this state is outdated
        if (par != 2) {
            if (d > dist[node][par]) continue;
        }

        for (auto [nb, wt] : adj[node]) {
            int new_par = wt % 2; // 0=even, 1=odd

            // Skip if same parity as last edge
            if (par == new_par) continue;

            long long new_dist = d + wt;

            if (new_dist < dist[nb][new_par]) {
                dist[nb][new_par] = new_dist;
                pq.push({new_dist, nb, new_par});
            }
        }
    }

    long long ans = min(dist[n][0], dist[n][1]);
    cout << (ans == INF ? -1 : ans) << "\n";

    return 0;
}
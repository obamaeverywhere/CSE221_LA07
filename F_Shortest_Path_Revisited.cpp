#include <bits/stdc++.h>
using namespace std;

long long inf = 1e18;

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, d;
    cin >> n >> m >> s >> d;

    vector<vector<pair<int, int>>> adj(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }

    vector<long long> dist1(n + 1, inf);
    vector<long long> dist2(n + 1, inf);

    priority_queue<
        pair<long long, int>,
        vector<pair<long long, int>>,
        greater<pair<long long, int>>
    > pq;

    dist1[s] = 0;
    pq.push({0, s});

    while (!pq.empty()) {
        auto [cost, u] = pq.top();
        pq.pop();

        if (cost > dist2[u]) continue;

        for (auto [v, w] : adj[u]) {
            long long newCost = cost + w;

            if (newCost < dist1[v]) {
                dist2[v] = dist1[v];
                dist1[v] = newCost;
                pq.push({dist1[v], v});
            }
            else if (newCost > dist1[v] && newCost < dist2[v]) {
                dist2[v] = newCost;
                pq.push({dist2[v], v});
            }
        }
    }

    if (dist2[d] == inf)
        cout << -1 << '\n';
    else
        cout << dist2[d] << '\n';

    return 0;
}
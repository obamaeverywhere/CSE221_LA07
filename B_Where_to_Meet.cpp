#include <bits/stdc++.h>
using namespace std;

long long infinty = 1e18;

vector<long long> dijk(int source,vector<vector<pair<long long,int>>> &adj) {
    int n = adj.size() - 1;
    vector<long long> dist(n + 1, infinty);
    priority_queue <pair<long long, int>, vector<pair<long long, int>>, greater < pair < long long, int >>> pq;
    dist[source] = 0;
    pq.push({0, source});
    while(!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if(d>dist[u]) continue;

        for(auto [v,w] : adj[u])  {
            if(dist[u]+w<dist[v]) {
                dist[v] = dist[u] + w;
                pq.push({dist[v], v});
            }
        }
    }
    return dist;
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    vector<vector<pair<long long, int>>> adj(n + 1);
    for (int i = 0; i < m; i++)
    {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
    }
    vector<long long> distS = dijk(s, adj);
    vector<long long> distT = dijk(t, adj);

    long long bestD = infinty;
    int bestN = -1;

     for (int i = 1; i <= n; i++) {
        // if (distS[i] == infinty || distT[i] == infinty) continue;

        long long meetTime = max(distS[i], distT[i]);

        if (meetTime < bestD) {
            bestD = meetTime;
            bestN = i;
        }
    }

    if (bestN == -1) {
        cout << -1 << '\n';
    } else {
        cout << bestD << " " << bestN << '\n';
    }
}
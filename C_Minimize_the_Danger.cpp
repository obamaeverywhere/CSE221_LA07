#include <bits/stdc++.h>
using namespace std;
long long inf = 1e18;
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector < vector<pair<int, int>>> adj(n + 1);
    for (int i = 0; i < m;i++) {
        int u, v, w;
        cin >> u >> v >> w;
        adj[u].push_back({v, w});
        adj[v].push_back({u, w});
    }
    vector<long long> danger(n + 1, inf);

    priority_queue <pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;

    danger[1] = 0;
    pq.push({0, 1});     //danger,source

    while(!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        for(auto [v,w] : adj[u]) {
            long long dan = max(d, (long long)w);
            if(dan<danger[v]) {
                danger[v] = dan;
                pq.push({danger[v], v});
            }
        }
    }
    for (int i = 1; i <= n;i++) {
        if(danger[i]==inf)
            cout << -1 << " " ;
        else
            cout << danger[i] << " ";
    }
    cout << endl;
}
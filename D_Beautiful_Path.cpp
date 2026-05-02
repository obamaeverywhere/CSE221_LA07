#include <bits/stdc++.h>
using namespace std;
long long inf = 1e18;
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s, d;
    cin >> n >> m >> s >> d;
    vector<int> weight(n + 1);
    for (int i = 1; i <= n;i++)
        cin >> weight[i];
    vector<vector<int>> adj(n + 1);
    for (int i = 0; i < m; i++)
    {
        int u, v;
        cin >> u >> v;
        adj[u].push_back(v);
        // adj[v].push_back(u);
    }
    vector<long long> distance(n + 1, inf);

    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<pair<long long, int>>> pq;

    distance[s] = weight[s];
    pq.push({distance[s],s});

    while(!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();

        for(auto v :adj[u]) {
            long long cost = distance[u] + weight[v];
            if(cost<distance[v]){
                distance[v] = cost;
                pq.push({distance[v], v});
            }
        }
    }
    if(distance[d]==inf)
        cout << -1 << endl;
    else
        cout << distance[d] << endl;
}
#include <bits/stdc++.h>
using namespace std;
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s, d;
    cin >> n >> m >> s >> d;
    vector<int> u(m);
    vector<int> v(m);
    vector<long long> w(m);
    for (int i = 0; i < m; i++)
        cin >> u[i];
    for (int i = 0; i < m; i++)
        cin >> v[i];
    for (int i = 0; i < m; i++)
        cin >> w[i];

    vector<vector<pair<int, long long>>> adj(n + 1);

    for (int i = 0; i < m;i++) {
        adj[u[i]].push_back({v[i], w[i]});
    }
    
    //main algo(dijkstra)
    long long infinity = 1e18;
    vector<long long> distance(n + 1,infinity);
    vector<int> par(n + 1, -1);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater < pair < long long, int >>> pq;

    distance[s] = 0;
    pq.push({0, s});
    while(!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if(d>distance[u]) continue;
        for(auto [v,w] : adj[u]) {
            if(distance[u]+ w < distance[v]) {
                distance[v] = distance[u] + w;
                par[v] = u;
                pq.push({distance[v], v});
            }
        }
    }
    if(distance[d]==infinity)
        cout << -1 << endl;
    else {
        cout << distance[d] << endl;
        vector<int> p;
        int cur = d;
        while(cur!=-1) {
            p.push_back(cur);
            cur = par[cur];
        }
        reverse(p.begin(), p.end());
        for(auto it : p) {
            cout << it << " ";
        }
        cout << endl;
    }
}
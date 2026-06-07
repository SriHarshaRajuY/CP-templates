#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;
const int inf = 4000000000000000000LL;

// Prim MST using set erase/decrease-key style.
// This Solve() expects 0-indexed vertices. Time: O((n + m) log n), Memory: O(n + m).
void Solve(){
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> *edges = new vector<pair<int, int>>[n];
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        edges[a].push_back({b, c});
        edges[b].push_back({a, c});
    }

    set<pair<int, int>> pq;
    vector<int> dist(n, inf);
    vector<bool> visited(n);
    vector<int> parent(n, -1);
    dist[0] = 0;
    pq.insert({0, 0});

    int taken = 0;
    while (!pq.empty() && taken < n) {
        pair<int, int> top = *pq.begin();
        pq.erase(top);
        int best = top.second;
        if (visited[best]) continue;
        visited[best] = true;
        taken++;
        for (auto j : edges[best]) {
            if (!visited[j.first] && dist[j.first] > j.second) {
                pq.erase({dist[j.first], j.first});
                dist[j.first] = j.second;
                pq.insert({dist[j.first], j.first});
                parent[j.first] = best;
            }
        }
    }

    if (taken != n) {
        cout << "IMPOSSIBLE\n";
        return;
    }
    for (int i = 1; i < n; i++) {
        if (parent[i] < i) cout << parent[i] << " " << i << " " << dist[i] << '\n';
        else cout << i << " " << parent[i] << " " << dist[i] << '\n';
    }
}

signed main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    int t=1;
    cin >> t;
    while(t--) {
        Solve();
    }
    return 0;

}

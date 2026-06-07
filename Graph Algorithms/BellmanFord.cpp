#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;
const int inf = 4000000000000000000LL;

// Bellman-Ford for directed weighted graphs with possible negative edges.
// edges[u] contains {v, w}. negcycle receives vertices affected by reachable negative cycles.
// Time: O(nm), Memory: O(n + m). Use 0-indexed vertices.
void bellmanford(int n, int src, vector<pair<int, int>> *edges, vector<int>& dist, set<int>& negcycle) {
    fill(dist.begin(), dist.end(), inf);
    dist[src] = 0;
    vector<pair<int, pair<int, int>>> edge;
    for (int i = 0; i < n; i++) {
        for (auto j : edges[i]) {
            edge.push_back({j.second, {i, j.first}});
        }
    }
    for (int i = 0; i < n - 1; i++) {
        bool changed = false;
        for (auto j : edge) {
            int u = j.second.first;
            int v = j.second.second;
            int w = j.first;
            if (dist[u] == inf) continue;
            if (dist[v] > dist[u] + w) {
                dist[v] = dist[u] + w;
                changed = true;
            }
        }
        if (!changed) break;
    }
    queue<int> q;
    for (int i = 0; i < n; i++) {
        for (auto j : edge) {
            int u = j.second.first;
            int v = j.second.second;
            int w = j.first;
            if (dist[u] != inf && dist[v] > dist[u] + w && !negcycle.count(v)) {
                negcycle.insert(v);
                q.push(v);
            }
        }
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (auto e : edges[u]) {
            if (!negcycle.count(e.first)) {
                negcycle.insert(e.first);
                q.push(e.first);
            }
        }
    }
}

void Solve(){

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

#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;
const int inf = 4000000000000000000LL;

// Dijkstra for non-negative weighted graphs.
// adj[u] contains {v, w}. Unreachable nodes keep dist = inf.
// Time: O((n + m) log n), Memory: O(n + m). Use 0-indexed vertices.
void dijkstra(int src, int n, vector<int>& dist, vector<int>& parent, vector<pair<int, int>> *adj) {
    dist.assign(n, inf);
    parent.assign(n, -1);
    dist[src] = 0;
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    pq.push(make_pair(0, src));
    while (!pq.empty()) {
        pair<int, int> cur = pq.top();
        int d = cur.first;
        int v = cur.second;
        pq.pop();
        if (d != dist[v]) continue;
        for (auto edge : adj[v]) {
            if (dist[v] + edge.second < dist[edge.first]) {
                dist[edge.first] = dist[v] + edge.second;
                parent[edge.first] = v;
                pq.push(make_pair(dist[edge.first], edge.first));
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

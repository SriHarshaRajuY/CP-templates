#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;
const int inf = 4000000000000000000LL;

// Floyd-Warshall all-pairs shortest paths.
// adj[u] contains {v, w}. Handles negative edges, but inspect dist[i][i] < 0 for negative cycles.
// Time: O(n^3), Memory: O(n^2). Use only when n is small enough.
void floydwarshall(int n, vector<pair<int, int>> *adj, vector<vector<int>>& dist) {
    dist.assign(n, vector<int>(n, inf));
    for (int i = 0; i < n; i++) {
        dist[i][i] = 0;
    }
    for (int i = 0; i < n; i++) {
        for (auto j : adj[i]) {
            dist[i][j.first] = min(dist[i][j.first], j.second);
        }
    }
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (dist[i][k] < inf && dist[k][j] < inf) {
                    dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
                }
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

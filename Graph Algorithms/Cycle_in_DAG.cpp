#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Directed cycle detection using DFS colors.
// Time: O(n + m), Memory: O(n). Use 0-indexed vertices internally.
bool dfs(int start, vector<int>* edges, bool* white, bool* grey, bool* black) {
    white[start] = false;
    grey[start] = true;
    for (auto i : edges[start]) {
        if (grey[i]) return false;
        if (white[i]) {
            bool ok = dfs(i, edges, white, grey, black);
            if (!ok) return false;
        }
    }
    grey[start] = false;
    black[start] = true;
    return true;
}

bool hascycle(int n, vector<int>* edges) {
    bool *white = new bool[n]();
    bool *grey = new bool[n]();
    bool *black = new bool[n]();
    for (int i = 0; i < n; i++) white[i] = true;
    for (int i = 0; i < n; i++) {
        if (white[i]) {
            bool ok = dfs(i, edges, white, grey, black);
            if (!ok) return true;
        }
    }
    return false;
}

void Solve(){
    int n, m;
    cin >> n >> m;
    vector<int>* edges = new vector<int>[n];
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        u--;
        v--;
        edges[u].push_back(v);
    }
    bool cycle = hascycle(n, edges);
    if (cycle) cout << "IMPOSSIBLE" << '\n';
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

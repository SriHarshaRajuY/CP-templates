#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Euler circuit in an undirected multigraph.
// Pass every undirected edge exactly once as {u, v}. Returns empty if no circuit exists.
// Time: O(n + m), Memory: O(n + m). Use 0-indexed vertices.
vector<int> eulercircuit(int n, vector<pair<int, int>>& edgelist) {
    vector<vector<pair<int, int>>> graph(n);
    vector<int> degree(n);
    for (int id = 0; id < (int)edgelist.size(); id++) {
        int u = edgelist[id].first;
        int v = edgelist[id].second;
        graph[u].push_back({v, id});
        graph[v].push_back({u, id});
        degree[u]++;
        degree[v]++;
    }

    int start = -1;
    for (int i = 0; i < n; i++) {
        if (degree[i] & 1) return {};
        if (!graph[i].empty()) start = i;
    }
    if (start == -1) return {};

    vector<int> path;
    vector<int> ptr(n);
    vector<bool> used(edgelist.size(), false);
    function<void(int)> dfs = [&](int u) {
        while (ptr[u] < (int)graph[u].size()) {
            int v = graph[u][ptr[u]].first;
            int id = graph[u][ptr[u]].second;
            ptr[u]++;
            if (used[id]) continue;
            used[id] = true;
            dfs(v);
        }
        path.push_back(u);
    };

    dfs(start);
    if ((int)path.size() != (int)edgelist.size() + 1) return {};
    reverse(path.begin(), path.end());
    return path;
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

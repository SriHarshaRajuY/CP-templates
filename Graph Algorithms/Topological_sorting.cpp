#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Kahn topological sorting for directed graphs.
// Returns empty vector if the graph has a cycle. Time: O(n + m), Memory: O(n).
vector<int> toposort(int n, vector<int>* edges) {
    vector<int> ans;
    vector<int> indeg(n);
    for (int i = 0; i < n; i++) {
        for (int v : edges[i]) indeg[v]++;
    }
    queue<int> q;
    for (int i = 0; i < n; i++) {
        if (indeg[i] == 0) q.push(i);
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        ans.push_back(u);
        for (int v : edges[u]) {
            indeg[v]--;
            if (indeg[v] == 0) q.push(v);
        }
    }
    if ((int)ans.size() != n) return {};
    return ans;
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
    vector<int> ans = toposort(n, edges);
    if (ans.empty() && n > 0) {
        cout << "IMPOSSIBLE\n";
        return;
    }
    for (int i = 0; i < n; i++) cout << ans[i] + 1 << " ";
    cout << '\n';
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

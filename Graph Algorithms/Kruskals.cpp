#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Kruskal MST for undirected weighted graphs.
// This Solve() expects 0-indexed vertices. If input is 1-indexed, decrement a and b.
// Time: O(m log m), Memory: O(n + m). Prints IMPOSSIBLE if graph is disconnected.
int findset(int a, vector<int>& parent) {
    return parent[a] = (parent[a] == a ? a : findset(parent[a], parent));
}

void unionset(int a, int b, vector<int>& rank, vector<int>& parent) {
    a = findset(a, parent);
    b = findset(b, parent);
    if (a == b) return;
    if (rank[a] == rank[b]) rank[a]++;
    if (rank[a] > rank[b]) parent[b] = a;
    else parent[a] = b;
}

void Solve(){
    int n, m;
    cin >> n >> m;
    vector<int> parent(n), rank(n, 0);
    for (int i = 0; i < n; i++) parent[i] = i;

    vector<pair<int, pair<int, int>>> edges;
    for (int i = 0; i < m; i++) {
        int a, b, c;
        cin >> a >> b >> c;
        edges.push_back({c, {a, b}});
    }
    sort(edges.begin(), edges.end());

    vector<pair<pair<int, int>, int>> ans;
    for (auto i : edges) {
        if ((int)ans.size() == n - 1) break;
        int a = i.second.first;
        int b = i.second.second;
        if (findset(a, parent) != findset(b, parent)) {
            unionset(a, b, rank, parent);
            ans.push_back({{min(a, b), max(a, b)}, i.first});
        }
    }
    if ((int)ans.size() != n - 1) {
        cout << "IMPOSSIBLE\n";
        return;
    }
    for (auto i : ans) {
        cout << i.first.first << " " << i.first.second << " " << i.second << '\n';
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

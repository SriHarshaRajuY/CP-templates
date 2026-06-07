#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Kosaraju SCC decomposition for directed graphs.
// getscc returns components as lists of vertices. Time: O(n + m), Memory: O(n + m).
void toposort(int start, vector<int>* edges, vector<int>& topo, vector<bool>& visited) {
    visited[start] = true;
    for (auto i : edges[start]) {
        if (!visited[i]) toposort(i, edges, topo, visited);
    }
    topo.push_back(start);
}

void getcomponent(int start, vector<int>* edges, vector<int>& comp, vector<bool>& visited) {
    comp.push_back(start);
    visited[start] = true;
    for (auto i : edges[start]) {
        if (!visited[i]) getcomponent(i, edges, comp, visited);
    }
}

vector<vector<int>> getscc(int n, vector<int>* edges, vector<int>* rev) {
    vector<bool> visited(n);
    vector<int> topo;
    for (int i = 0; i < n; i++) {
        if (!visited[i]) toposort(i, edges, topo, visited);
    }
    fill(visited.begin(), visited.end(), false);
    vector<vector<int>> scc;
    for (int i = (int)topo.size() - 1; i >= 0; i--) {
        if (!visited[topo[i]]) {
            vector<int> comp;
            getcomponent(topo[i], rev, comp, visited);
            scc.push_back(comp);
        }
    }
    return scc;
}

void Solve(){
    int n, e;
    cin >> n >> e;
    vector<int> *edges = new vector<int>[n];
    vector<int> *rev = new vector<int>[n];
    for (int i = 0; i < e; i++) {
        int a, b;
        cin >> a >> b;
        edges[a - 1].push_back(b - 1);
        rev[b - 1].push_back(a - 1);
    }
    vector<vector<int>> scc = getscc(n, edges, rev);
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

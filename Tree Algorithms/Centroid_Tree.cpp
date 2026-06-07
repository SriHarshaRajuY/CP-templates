#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Centroid decomposition tree for an undirected tree.
// edges stores edge ids, tree receives centroid-tree edges. Time: O(n log n), Memory: O(n).
vector<pair<int, int>> edgelist;
vector<bool> deleted;
vector<int> subtree;

inline int getdest(int index, int src) {
    return edgelist[index].first ^ edgelist[index].second ^ src;
}

void computesubtree(int root, vector<int>* edges, int parent) {
    subtree[root] = 1;
    for (auto i : edges[root]) {
        int dest = getdest(i, root);
        if (!deleted[i] && dest != parent) {
            computesubtree(dest, edges, root);
            subtree[root] += subtree[dest];
        }
    }
}

int findcentroid(int root, vector<int>* edges, int n, int parent) {
    for (auto i : edges[root]) {
        int dest = getdest(i, root);
        if (!deleted[i] && dest != parent && subtree[dest] > n / 2) {
            return findcentroid(dest, edges, n, root);
        }
    }
    return root;
}

int decompose(int root, vector<int>* edges, vector<int>* tree, int parent) {
    computesubtree(root, edges, -1);
    int n = subtree[root];
    root = findcentroid(root, edges, n, -1);
    if (parent != -1) {
        tree[root].push_back(parent);
        tree[parent].push_back(root);
    }
    for (auto i : edges[root]) {
        int dest = getdest(i, root);
        if (deleted[i]) continue;
        deleted[i] = true;
        decompose(dest, edges, tree, root);
    }
    return root;
}

void Solve(){
    int n;
    cin >> n;
    edgelist.clear();
    deleted.clear();
    vector<int>* edges = new vector<int>[n];
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        edges[a].push_back((int)edgelist.size());
        edges[b].push_back((int)edgelist.size());
        edgelist.push_back({a, b});
        deleted.push_back(false);
    }
    vector<int>* tree = new vector<int>[n];
    subtree.assign(n, 0);
    int root = decompose(0, edges, tree, -1);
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

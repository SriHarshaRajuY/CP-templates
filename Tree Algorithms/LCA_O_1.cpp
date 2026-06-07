#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// O(1) LCA using Euler tour + sparse table RMQ.
// Build: O(n log n), Query: O(1), Memory: O(n log n). Use 0-indexed vertices.
template<typename node_t>
struct sparsetable {
    vector<vector<node_t>> table;
    vector<int> logs;
    int n;
    int maxlog;
    vector<int> arr;

    sparsetable() {}

    sparsetable(int n, vector<int>& a) {
        this->n = n;
        arr = a;
        logs.assign(n + 1, 0);
        maxlog = n > 1 ? (int)log2(n) : 0;
        for (int i = 2; i <= n; i++) logs[i] = logs[i / 2] + 1;
        table.assign(n, vector<node_t>(maxlog + 1, node_t()));
        build();
    }

    void build() {
        for (int i = 0; i < n; i++) table[i][0] = node_t(arr[i], i);
        for (int i = 1; i <= maxlog; i++) {
            for (int j = 0; j + (1 << i) <= n; j++) {
                table[j][i].merge(table[j][i - 1], table[j + (1 << (i - 1))][i - 1]);
            }
        }
    }

    node_t querynormal(int l, int r) {
        if (n == 0 || l > r) return node_t();
        node_t ans;
        for (int j = logs[r - l + 1]; j >= 0; j--) {
            if ((1 << j) <= r - l + 1) {
                ans.merge(ans, table[l][j]);
                l += (1 << j);
            }
        }
        return ans;
    }

    node_t queryidempotent(int l, int r) {
        if (n == 0 || l > r) return node_t();
        int j = logs[r - l + 1];
        node_t ans;
        ans.merge(table[l][j], table[r - (1 << j) + 1][j]);
        return ans;
    }
};

struct node {
    int val;
    int index;

    node() {
        val = (int)1e9;
        index = -1;
    }

    node(int v, int idx) {
        val = v;
        index = idx;
    }

    void merge(node& l, node& r) {
        if (l.val < r.val) {
            val = l.val;
            index = l.index;
        } else {
            val = r.val;
            index = r.index;
        }
    }
};

struct lcaone {
    int n;
    vector<int> euler;
    vector<int> index;
    vector<int> nodes;
    sparsetable<node> sp;

    lcaone(int n, vector<int>* edges, int root) {
        this->n = n;
        index.resize(n);
        dfs(root, edges, -1, 0);
        sp = sparsetable<node>((int)euler.size(), euler);
    }

    void dfs(int root, vector<int>* edges, int parent, int height) {
        euler.push_back(height);
        nodes.push_back(root);
        index[root] = (int)euler.size() - 1;
        for (auto i : edges[root]) {
            if (i != parent) {
                dfs(i, edges, root, height + 1);
                euler.push_back(height);
                nodes.push_back(root);
            }
        }
    }

    inline int query(int a, int b) {
        int l = min(index[a], index[b]);
        int r = max(index[a], index[b]);
        return nodes[sp.queryidempotent(l, r).index];
    }

    inline int getdepth(int a) {
        return euler[index[a]];
    }
};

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

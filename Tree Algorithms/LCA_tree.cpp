#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// LCA with binary lifting for rooted trees.
// Build: O(n log n), Query: O(log n), Memory: O(n log n). Use 0-indexed vertices.
struct binarylifting {
    int n;
    int maxlog;
    int maxreq;
    vector<vector<int>> parent;
    vector<int> logs;
    bool ready = false;

    binarylifting(int n, vector<int>* edges, int req, int root) {
        this->n = n;
        maxlog = 0;
        while ((1LL << maxlog) <= max(1LL, req)) maxlog++;
        maxreq = req;
        parent.assign(n, vector<int>(maxlog + 1, -1));
        fillparent(root, edges);
        if (maxreq <= 1000000LL) precomputelogs();
    }

    void fillparent(int root, vector<int>* edges) {
        vector<bool> visited(n);
        dfs(root, edges, visited);
        int mid = -1;
        for (int i = 1; i <= maxlog; i++) {
            for (int j = 0; j < n; j++) {
                mid = parent[j][i - 1];
                if (mid != -1) parent[j][i] = parent[mid][i - 1];
            }
        }
    }

    void dfs(int root, vector<int>* edges, vector<bool>& visited) {
        visited[root] = true;
        for (auto i : edges[root]) {
            if (!visited[i]) {
                parent[i][0] = root;
                dfs(i, edges, visited);
            }
        }
    }

    void precomputelogs() {
        ready = true;
        logs.resize(maxreq + 1);
        if (maxreq == 0) return;
        logs[1] = 0;
        for (int i = 2; i <= maxreq; i++) logs[i] = logs[i / 2] + 1;
    }

    int kthparent(int start, int k) {
        int node = start;
        while (k > 0) {
            if (node == -1) return -1;
            int x = getlog(k);
            if (x > maxlog) return -1;
            node = parent[node][x];
            if (node == -1) return node;
            k -= (1 << x);
        }
        return node;
    }

    inline int getlog(int x) {
        return ready ? logs[x] : log2(x);
    }
};

struct lca {
    int n;
    vector<int> level;

    lca(int n, vector<int>* edges, int root) {
        this->n = n;
        level.resize(n);
        dfs(root, edges, -1);
    }

    void dfs(int root, vector<int>* edges, int parent) {
        for (auto i : edges[root]) {
            if (i != parent) {
                level[i] = level[root] + 1;
                dfs(i, edges, root);
            }
        }
    }

    int getlca(int a, int b, binarylifting& bl) {
        if (level[a] > level[b]) swap(a, b);
        b = bl.kthparent(b, level[b] - level[a]);
        if (b == -1) return -1;
        if (a == b) return a;
        for (int i = bl.maxlog; i >= 0; i--) {
            int p1 = bl.parent[a][i];
            int p2 = bl.parent[b][i];
            if (p2 != p1 && p1 != -1 && p2 != -1) {
                a = p1;
                b = p2;
            }
        }
        return bl.parent[a][0];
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

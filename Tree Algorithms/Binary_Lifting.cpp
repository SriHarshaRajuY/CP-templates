#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Binary lifting for kth ancestor in a rooted tree.
// requirement must be at least the maximum k you will query.
// Time: build O(n log requirement), query O(log requirement), Memory: O(n log requirement).
struct binarylifting {
    int n;
    int maxlog;
    int maxreq;
    vector<vector<int>> parent;

    binarylifting(int n, vector<int>* edges, int req, int root) {
        this->n = n;
        maxlog = 0;
        while ((1LL << maxlog) <= max(1LL, req)) maxlog++;
        maxreq = req;
        parent.assign(n, vector<int>(maxlog + 1, -1));
        fillparent(root, edges);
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

    int kthparent(int x, int k) {
        for (int i = 0; i <= maxlog; i++) {
            if ((k >> i) & 1) {
                if (x == -1) return x;
                x = parent[x][i];
            }
        }
        return x;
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

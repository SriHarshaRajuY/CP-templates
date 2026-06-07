#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Sparse table for static range queries.
// queryidempotent: O(1) for min/max/gcd. querynormal: O(log n) for xor/sum-like merges.
// Build: O(n log n), Memory: O(n log n). 0-indexed inclusive ranges.
template<typename node_t>
struct sparsetable {
    vector<vector<node_t>> table;
    int n;
    int maxlog;
    vector<int> logs;

    sparsetable() {}

    sparsetable(int n, vector<int>& a) {
        this->n = n;
        if (n == 0) {
            maxlog = 0;
            return;
        }
        logs.assign(n + 1, 0);
        maxlog = n > 1 ? (int)log2(n) : 0;
        for (int i = 2; i <= n; i++) logs[i] = logs[i / 2] + 1;
        table.assign(n, vector<node_t>(maxlog + 1, node_t()));
        for (int i = 0; i < n; i++) table[i][0] = node_t(a[i]);
        for (int j = 1; j <= maxlog; j++)
            for (int i = 0; i + (1 << j) <= n; i++)
                table[i][j].merge(table[i][j - 1], table[i + (1 << (j - 1))][j - 1]);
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

    node() {
        val = 0;
    }

    node(int v) {
        val = v;
    }

    void merge(node& l, node& r) {
        val = l.val ^ r.val;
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

#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Disjoint Set Union with path compression and union by rank.
// Amortized Time: almost O(1), Memory: O(n). Use 0-indexed vertices.
struct dsu {
    int n;
    vector<int> rank;
    vector<int> parent;

    dsu(int n) {
        this->n = n;
        rank.assign(n, 0);
        parent.resize(n);
        for (int i = 0; i < n; i++) parent[i] = i;
    }

    int get(int a) {
        return parent[a] = (parent[a] == a ? a : get(parent[a]));
    }

    void merge(int a, int b) {
        a = get(a);
        b = get(b);
        if (a == b) return;
        if (rank[a] == rank[b]) rank[a]++;
        if (rank[a] > rank[b]) parent[b] = a;
        else parent[a] = b;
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

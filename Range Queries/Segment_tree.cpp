#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Generic point-update segment tree.
// Customize node::merge and update::apply for sum/min/max/gcd/etc.
// Time: build O(n), update O(log n), query O(log n). 0-indexed ranges.
template<typename node_t, typename update_t>
struct segtree {
    vector<node_t> tree;
    int n;
    int size;

    segtree() {}

    segtree(int n, vector<int>& a) {
        this->n = n;
        if (n == 0) {
            size = 0;
            return;
        }
        size = 1;
        while (size < 2 * n) size <<= 1;
        tree.resize(size, node_t());
        build(a, 0, n - 1, 1);
    }

    void build(vector<int>& a, int l, int r, int idx) {
        if (l == r) {
            tree[idx] = node_t(a[l]);
            return;
        }
        int mid = (l + r) / 2;
        build(a, l, mid, 2 * idx);
        build(a, mid + 1, r, 2 * idx + 1);
        tree[idx].merge(tree[2 * idx], tree[2 * idx + 1]);
    }

    void change(int l, int r, int idx, int pos, update_t& upd) {
        if (l == r) {
            upd.apply(tree[idx]);
            return;
        }
        int mid = (l + r) / 2;
        if (pos <= mid) change(l, mid, 2 * idx, pos, upd);
        else change(mid + 1, r, 2 * idx + 1, pos, upd);
        tree[idx].merge(tree[2 * idx], tree[2 * idx + 1]);
    }

    node_t get(int l, int r, int idx, int ql, int qr) {
        if (l > qr || r < ql) return node_t();
        if (l >= ql && r <= qr) return tree[idx];
        int mid = (l + r) / 2;
        node_t left = get(l, mid, 2 * idx, ql, qr);
        node_t right = get(mid + 1, r, 2 * idx + 1, ql, qr);
        node_t ans;
        ans.merge(left, right);
        return ans;
    }

    void makeupdate(int pos, int val) {
        if (n == 0) return;
        update_t upd(val);
        change(0, n - 1, 1, pos, upd);
    }

    node_t makequery(int l, int r) {
        if (n == 0 || l > r) return node_t();
        return get(0, n - 1, 1, l, r);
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
        val = l.val + r.val;
    }
};

struct update {
    int val;

    update(int v) {
        val = v;
    }

    void apply(node& cur) {
        cur.val = val;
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

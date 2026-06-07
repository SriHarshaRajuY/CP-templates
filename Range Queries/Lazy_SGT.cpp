#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Generic lazy segment tree for range updates and range queries.
// Current node/update example: range assign + range sum. Edit merge/apply/combine per problem.
// Time: build O(n), update O(log n), query O(log n). 0-indexed ranges.
template<typename node_t, typename update_t>
struct lazysegtree {
    vector<node_t> tree;
    vector<bool> lazy;
    vector<update_t> updates;
    int n;
    int size;

    lazysegtree() {}

    lazysegtree(int n, vector<int>& a) {
        this->n = n;
        if (n == 0) {
            size = 0;
            return;
        }
        size = 1;
        while (size < 2 * n) size <<= 1;
        tree.resize(size, node_t());
        lazy.resize(size, false);
        updates.resize(size, update_t());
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

    void applynode(int idx, int l, int r, update_t& upd) {
        if (l != r) {
            lazy[idx] = true;
            updates[idx].combine(upd, l, r);
        }
        upd.apply(tree[idx], l, r);
    }

    void push(int idx, int l, int r) {
        if (lazy[idx]) {
            int mid = (l + r) / 2;
            applynode(2 * idx, l, mid, updates[idx]);
            applynode(2 * idx + 1, mid + 1, r, updates[idx]);
            updates[idx] = update_t();
            lazy[idx] = false;
        }
    }

    void change(int l, int r, int idx, int ql, int qr, update_t& upd) {
        if (l > qr || r < ql) return;
        if (l >= ql && r <= qr) {
            applynode(idx, l, r, upd);
            return;
        }
        push(idx, l, r);
        int mid = (l + r) / 2;
        change(l, mid, 2 * idx, ql, qr, upd);
        change(mid + 1, r, 2 * idx + 1, ql, qr, upd);
        tree[idx].merge(tree[2 * idx], tree[2 * idx + 1]);
    }

    node_t get(int l, int r, int idx, int ql, int qr) {
        if (l > qr || r < ql) return node_t();
        if (l >= ql && r <= qr) {
            push(idx, l, r);
            return tree[idx];
        }
        push(idx, l, r);
        int mid = (l + r) / 2;
        node_t left = get(l, mid, 2 * idx, ql, qr);
        node_t right = get(mid + 1, r, 2 * idx + 1, ql, qr);
        node_t ans;
        ans.merge(left, right);
        return ans;
    }

    void makeupdate(int l, int r, int val) {
        if (n == 0 || l > r) return;
        update_t upd(val);
        change(0, n - 1, 1, l, r, upd);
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

    update() {
        val = 0;
    }

    update(int v) {
        val = v;
    }

    void apply(node& cur, int l, int r) {
        cur.val = val * (r - l + 1);
    }

    void combine(update& newer, int l, int r) {
        val = newer.val;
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

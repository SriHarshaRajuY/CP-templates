#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;
const int inf = 4000000000000000000LL;

// Heavy-Light Decomposition for path maximum query + point update on node values.
// Build: O(n log n), Query/Update: O(log^2 n), Memory: O(n log n). Use 0-indexed vertices internally.
struct binarylifting {
    int n;
    int maxlog;
    int maxreq;
    vector<vector<int>> parent;
    vector<int> *edges;
    vector<int> logs;
    bool ready = false;

    binarylifting() {}

    binarylifting(int n, vector<int>* edges, int req, int root) {
        this->n = n;
        this->edges = edges;
        maxlog = 0;
        while ((1LL << maxlog) <= max(1LL, req)) maxlog++;
        maxreq = req;
        parent.assign(n, vector<int>(maxlog + 1, -1));
        fillparent(root);
        if (maxreq <= 1000000LL) precomputelogs();
    }

    void fillparent(int root) {
        vector<bool> visited(n);
        dfs(root, visited);
        int mid = -1;
        for (int i = 1; i <= maxlog; i++) {
            for (int j = 0; j < n; j++) {
                mid = parent[j][i - 1];
                if (mid != -1) parent[j][i] = parent[mid][i - 1];
            }
        }
    }

    void dfs(int root, vector<bool>& visited) {
        visited[root] = true;
        for (auto i : edges[root]) {
            if (!visited[i]) {
                parent[i][0] = root;
                dfs(i, visited);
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

    int getlog(int x) {
        return ready ? logs[x] : log2(x);
    }
};

struct lca {
    int n;
    binarylifting *bl;
    vector<int> level;
    vector<int> *edges;

    lca() {}

    lca(int n, vector<int>* edges, int root, binarylifting* bl) {
        this->n = n;
        this->bl = bl;
        this->edges = edges;
        level.resize(n);
        dfs(root, -1);
    }

    void dfs(int root, int parent) {
        for (auto i : edges[root]) {
            if (i != parent) {
                level[i] = level[root] + 1;
                dfs(i, root);
            }
        }
    }

    int getlca(int a, int b) {
        if (level[a] > level[b]) swap(a, b);
        b = bl->kthparent(b, level[b] - level[a]);
        if (b == -1) return -1;
        if (a == b) return a;
        for (int i = bl->maxlog; i >= 0; i--) {
            int p1 = bl->parent[a][i];
            int p2 = bl->parent[b][i];
            if (p2 != p1 && p1 != -1 && p2 != -1) {
                a = p1;
                b = p2;
            }
        }
        return bl->parent[a][0];
    }
};

template<typename node_t, typename update_t>
struct segtree {
    vector<node_t> tree;
    vector<int> arr;
    int n;

    segtree() {}

    segtree(int n, vector<int>& a) {
        this->n = n;
        arr = a;
        if (n == 0) return;
        tree.assign(4 * n, node_t());
        build(0, n - 1, 1);
    }

    void build(int l, int r, int idx) {
        if (l == r) {
            tree[idx] = node_t(arr[l]);
            return;
        }
        int mid = (l + r) / 2;
        build(l, mid, 2 * idx);
        build(mid + 1, r, 2 * idx + 1);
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

    node_t query(int l, int r, int idx, int ql, int qr) {
        if (l > qr || r < ql) return node_t();
        if (l >= ql && r <= qr) return tree[idx];
        int mid = (l + r) / 2;
        node_t left = query(l, mid, 2 * idx, ql, qr);
        node_t right = query(mid + 1, r, 2 * idx + 1, ql, qr);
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
        return query(0, n - 1, 1, l, r);
    }
};

struct node {
    int val;

    node() {
        val = -inf;
    }

    node(int v) {
        val = v;
    }

    void merge(node& l, node& r) {
        val = max(l.val, r.val);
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

template<typename node_t, typename update_t>
struct hld {
    int n;
    int root;
    vector<int> *edges;
    vector<int> bigchild;
    vector<int> subtree;
    vector<int> chain;
    vector<int> label;
    vector<int> values;
    segtree<node_t, update_t> seg;
    lca *lcaobj;
    binarylifting *bl;

    hld(int n, vector<int>* edges, int root, vector<int>& values, lca* lcaobj) {
        this->n = n;
        this->edges = edges;
        this->root = root;
        this->values = values;
        this->lcaobj = lcaobj;
        bl = lcaobj->bl;
        bigchild.resize(n);
        subtree.resize(n);
        chain.resize(n);
        label.resize(n);
        dfsprecompute(root, -1);
        int timer = 0;
        dfslabels(root, -1, timer);
        for (int i = 0; i < n; i++) chain[i] = i;
        dfschains(root, -1);
        seg = segtree<node_t, update_t>(n, values);
        for (int i = 0; i < n; i++) seg.makeupdate(label[i], values[i]);
    }

    void dfsprecompute(int root, int parent) {
        subtree[root] = 1;
        bigchild[root] = -1;
        int best = -1;
        for (auto i : edges[root]) {
            if (i != parent) {
                dfsprecompute(i, root);
                subtree[root] += subtree[i];
                if (subtree[i] > best) {
                    bigchild[root] = i;
                    best = subtree[i];
                }
            }
        }
    }

    void dfslabels(int root, int parent, int& timer) {
        label[root] = timer++;
        if (bigchild[root] != -1) dfslabels(bigchild[root], root, timer);
        for (auto i : edges[root]) {
            if (i != parent && i != bigchild[root]) dfslabels(i, root, timer);
        }
    }

    void dfschains(int root, int parent) {
        if (bigchild[root] != -1) chain[bigchild[root]] = chain[root];
        for (auto i : edges[root]) {
            if (i != parent) dfschains(i, root);
        }
    }

    node_t querychain(int here, int reach) {
        node_t val = node_t();
        int top;
        while (lcaobj->level[here] > lcaobj->level[reach]) {
            top = chain[here];
            if (lcaobj->level[top] <= lcaobj->level[reach]) {
                top = bl->kthparent(here, lcaobj->level[here] - lcaobj->level[reach] - 1);
            }
            node_t left = val;
            node_t right = seg.makequery(label[top], label[here]);
            val.merge(left, right);
            here = bl->parent[top][0];
        }
        return val;
    }

    int findanswer(int u, int v) {
        int rootlca = lcaobj->getlca(u, v);
        if (rootlca == -1) return -inf;
        node_t left = querychain(u, rootlca);
        node_t right = querychain(v, rootlca);
        node_t merged;
        merged.merge(left, right);
        node_t mid = node_t(seg.makequery(label[rootlca], label[rootlca]));
        node_t ans;
        ans.merge(merged, mid);
        return ans.val;
    }

    void makeupdate(int u, int val) {
        seg.makeupdate(label[u], val);
    }
};

void Solve(){
    int n, q;
    cin >> n >> q;
    vector<int> values(n);
    for (int i = 0; i < n; i++) cin >> values[i];

    vector<int> *edges = new vector<int>[n];
    for (int i = 0; i < n - 1; i++) {
        int a, b;
        cin >> a >> b;
        edges[a - 1].push_back(b - 1);
        edges[b - 1].push_back(a - 1);
    }

    binarylifting blobj(n, edges, n, 0);
    lca lcaobj(n, edges, 0, &blobj);
    hld<node, update> hldobj(n, edges, 0, values, &lcaobj);

    while (q--) {
        int type, b, c;
        cin >> type >> b >> c;
        if (type == 1) {
            hldobj.makeupdate(b - 1, c);
        } else {
            cout << hldobj.findanswer(b - 1, c - 1) << " ";
        }
    }
    cout << '\n';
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

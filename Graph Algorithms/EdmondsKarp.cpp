#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;
const int inf = 4000000000000000000LL;

// Edmonds-Karp max flow for directed graphs with non-negative capacities.
// edges[u] contains {v, capacity}. Time: O(VE^2), Memory: O(V + E).
struct edge {
    int index;
    int src;
    int dest;
    int val;
    int residual;
};

struct flow {
    int n;
    int src;
    int dest;
    int iteration = 0;
    vector<edge> edgestore;
    vector<vector<int>> graph;
    vector<int> visited;
    bool solved;
    int total;

    flow(vector<pair<int, int>>* edges, int n, int s, int d) {
        this->n = n;
        src = s;
        dest = d;
        solved = false;
        total = 0;
        iteration = 1;
        visited.assign(n, 0);
        graph.resize(n);
        for (int i = 0; i < n; i++) {
            for (auto j : edges[i]) {
                edge e1 = {(int)edgestore.size(), i, j.first, j.second, (int)edgestore.size() + 1};
                edge e2 = {(int)edgestore.size() + 1, j.first, i, 0, (int)edgestore.size()};
                edgestore.push_back(e1);
                edgestore.push_back(e2);
                graph[i].push_back(e1.index);
                graph[j.first].push_back(e2.index);
            }
        }
    }

    int bfs(int root) {
        queue<int> q;
        q.push(root);
        visited[root] = iteration;
        vector<int> prev(n, -1);
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            if (node == dest) break;
            for (auto i : graph[node]) {
                edge e = edgestore[i];
                if (visited[e.dest] != iteration && e.val > 0) {
                    visited[e.dest] = iteration;
                    prev[e.dest] = e.index;
                    q.push(e.dest);
                }
            }
        }
        int cur = dest;
        if (prev[cur] == -1) return 0;
        int pushed = inf;
        while (prev[cur] != -1) {
            edge e = edgestore[prev[cur]];
            pushed = min(pushed, e.val);
            cur = e.src;
        }
        cur = dest;
        while (prev[cur] != -1) {
            edge e = edgestore[prev[cur]];
            e.val -= pushed;
            edgestore[e.index] = e;
            edgestore[e.residual].val += pushed;
            cur = e.src;
        }
        return pushed;
    }

    void edmondskarp() {
        while (true) {
            int pushed = bfs(src);
            if (pushed == 0) return;
            total += pushed;
            iteration++;
        }
    }

    int maxflow() {
        if (!solved) {
            solved = true;
            edmondskarp();
        }
        return total;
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

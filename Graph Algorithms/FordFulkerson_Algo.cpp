#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;
const int inf = 4000000000000000000LL;

// DFS Ford-Fulkerson max flow for directed graphs with non-negative integer capacities.
// Prefer Dinic/Edmonds-Karp for guaranteed polynomial bounds. This is useful for small/simple cases.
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

    int dfs(int root, int curflow) {
        visited[root] = iteration;
        if (root == dest) return curflow;
        for (auto i : graph[root]) {
            edge e1 = edgestore[i];
            edge e2 = edgestore[e1.residual];
            if (visited[e1.dest] != iteration && e1.val > 0) {
                int pushed = dfs(e1.dest, min(e1.val, curflow));
                if (pushed > 0) {
                    e1.val -= pushed;
                    e2.val += pushed;
                    edgestore[i] = e1;
                    edgestore[e1.residual] = e2;
                    return pushed;
                }
            }
        }
        return 0;
    }

    void fordfulkerson() {
        while (true) {
            int pushed = dfs(src, inf);
            if (pushed == 0) return;
            total += pushed;
            iteration++;
        }
    }

    int maxflow() {
        if (!solved) {
            solved = true;
            fordfulkerson();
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

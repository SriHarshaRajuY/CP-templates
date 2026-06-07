#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;
const int inf = 4000000000000000000LL;

// Prim MST using a priority queue.
// This Solve() expects 0-indexed vertices. Time: O((n + m) log n), Memory: O(n + m).
bool compareedge(pair<int, int> a, pair<int, int> b) {
    return a.second > b.second;
}

int getminvertex(bool* visited, int* weight, int n) {
    int ans = -1;
    int best = inf;
    for (int i = 0; i < n; i++) {
        if (!visited[i] && weight[i] < best) {
            best = weight[i];
            ans = i;
        }
    }
    return ans;
}

void prims(vector<pair<int, int>>* edges, int n) {
    bool* visited = new bool[n]();
    int* parent = new int[n];
    int* weight = new int[n];
    for (int i = 0; i < n; i++) weight[i] = inf;
    parent[0] = -1;
    weight[0] = 0;

    priority_queue<pair<int, int>, vector<pair<int, int>>, function<bool(pair<int, int>, pair<int, int>)>> pq(compareedge);
    pq.push({0, 0});

    int taken = 0;
    while (!pq.empty() && taken < n) {
        int minvertex = pq.top().first;
        pq.pop();
        while (!pq.empty() && visited[minvertex]) {
            minvertex = pq.top().first;
            pq.pop();
        }
        if (visited[minvertex]) break;
        visited[minvertex] = true;
        taken++;
        for (int j = 0; j < (int)edges[minvertex].size(); j++) {
            if (visited[edges[minvertex][j].first]) continue;
            if (weight[edges[minvertex][j].first] > edges[minvertex][j].second) {
                weight[edges[minvertex][j].first] = edges[minvertex][j].second;
                parent[edges[minvertex][j].first] = minvertex;
                pq.push({edges[minvertex][j].first, weight[edges[minvertex][j].first]});
            }
        }
    }

    if (taken != n) {
        cout << "IMPOSSIBLE\n";
        return;
    }
    for (int i = 1; i < n; i++) cout << i << " " << parent[i] << " " << weight[i] << '\n';
}

void Solve(){
    int n, e;
    cin >> n >> e;
    vector<pair<int, int>> *edges = new vector<pair<int, int>>[n];
    for (int i = 0; i < e; i++) {
        int a, b, weight;
        cin >> a >> b >> weight;
        edges[a].push_back({b, weight});
        edges[b].push_back({a, weight});
    }
    prims(edges, n);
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

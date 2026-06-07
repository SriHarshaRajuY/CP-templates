#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Mo's algorithm for offline static range queries.
// Customize range::add, range::rem, and range::save for the required answer.
// Time: O((n + q) * sqrt(n) * cost(add/rem)), Memory: O(n + q).
struct mocmp {
    int block;

    mocmp(int block) {
        this->block = block;
    }

    bool operator()(const pair<pair<int, int>, int>& a, const pair<pair<int, int>, int>& b) const {
        int ba = a.first.first / block;
        int bb = b.first.first / block;
        if (ba != bb) return ba < bb;
        return (ba & 1) ? a.first.second > b.first.second : a.first.second < b.first.second;
    }
};

template<typename range_t>
range_t moquery(int n, vector<int>& arr, vector<pair<int, int>>& queries) {
    int q = (int)queries.size();
    range_t cur(arr, q);
    if (n == 0 || q == 0) return cur;
    int block = max(1LL, (int)sqrt((long double)n));

    vector<pair<pair<int, int>, int>> ordered(q);
    for (int i = 0; i < q; i++) ordered[i] = {{queries[i].first, queries[i].second}, i};
    sort(ordered.begin(), ordered.end(), mocmp(block));

    int l = 0, r = -1;
    for (auto& item : ordered) {
        pair<int, int> bounds = item.first;
        int idx = item.second;
        int ql = bounds.first;
        int qr = bounds.second;
        while (r < qr) cur.add(arr[++r]);
        while (l > ql) cur.add(arr[--l]);
        while (r > qr) cur.rem(arr[r--]);
        while (l < ql) cur.rem(arr[l++]);
        cur.save(idx);
    }
    return cur;
}

struct range {
    int cur;
    vector<int> ans;

    range(vector<int>&, int q) {
        cur = 0;
        ans.assign(q, 0);
    }

    void add(int val) {
        cur += val;
    }

    void rem(int val) {
        cur -= val;
    }

    void save(int idx) {
        ans[idx] = cur;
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

#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Offline distinct count in ranges using coordinate compression + Fenwick tree.
// Input: 0-indexed inclusive queries [l, r], with 0 <= l <= r < n.
// Time: O((n + q) log n), Memory: O(n + q).
void bitupdate(int i, vector<int>& bit, int val) {
    for (i++; i < (int)bit.size(); i += i & -i) bit[i] += val;
}

int bitquery(int i, vector<int>& bit) {
    int sum = 0;
    for (i++; i > 0; i -= i & -i) sum += bit[i];
    return sum;
}

vector<int> distinctqueries(int n, int q, vector<int> arr, vector<pair<int, int>>& queries) {
    if (n == 0 || q == 0) return vector<int>(q, 0);

    map<int, int> compress;
    int id = 0;
    for (int& x : arr) {
        if (!compress.count(x)) compress[x] = id++;
        x = compress[x];
    }

    vector<pair<pair<int, int>, int>> ordered(q);
    for (int i = 0; i < q; i++) ordered[i] = {{queries[i].first + 1, queries[i].second + 1}, i};
    sort(ordered.begin(), ordered.end(), [](auto& a, auto& b) {
        return a.first.second < b.first.second;
    });

    vector<int> last(id, -1), bit(n + 1, 0), ans(q);
    int qi = 0;
    for (int i = 0; i < n; i++) {
        if (last[arr[i]] != -1) bitupdate(last[arr[i]], bit, -1);
        last[arr[i]] = i;
        bitupdate(i, bit, 1);
        while (qi < q && ordered[qi].first.second == i + 1) {
            int l = ordered[qi].first.first - 1;
            int r = ordered[qi].first.second - 1;
            ans[ordered[qi].second] = bitquery(r, bit) - (l > 0 ? bitquery(l - 1, bit) : 0);
            qi++;
        }
    }
    return ans;
}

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

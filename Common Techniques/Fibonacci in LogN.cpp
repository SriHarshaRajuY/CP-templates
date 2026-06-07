#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Returns F(n) modulo mod, where F(0)=0 and F(1)=1.
// Time: O(log n), Memory: O(1) apart from fixed 2x2 matrices.
vector<vector<int>> fibmul(const vector<vector<int>>& a, const vector<vector<int>>& b) {
    int n = (int)a.size();
    vector<vector<int>> c(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            for (int k = 0; k < n; k++)
                c[i][k] = (c[i][k] + a[i][j] * b[j][k]) % mod;
    return c;
}

vector<vector<int>> fibpow(vector<vector<int>> mat, int n) {
    vector<vector<int>> ans = {{1, 0}, {0, 1}};
    while (n > 0) {
        if (n & 1) ans = fibmul(ans, mat);
        mat = fibmul(mat, mat);
        n >>= 1;
    }
    return ans;
}

int nthfibonacci(int n) {
    if (n <= 1) return n;
    auto ans = fibpow({{1, 1}, {1, 0}}, n - 1);
    return ans[0][0];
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

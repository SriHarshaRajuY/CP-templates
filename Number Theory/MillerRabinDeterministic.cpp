#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Deterministic primality test for signed 64-bit integers.
// Time: O(log^2 n) with overflow-safe multiplication, Memory: O(1).
int modadd(int a, int b, int m) {
    if (a >= m - b) return a - (m - b);
    return a + b;
}

int modmul(int a, int b, int m) {
    int ans = 0;
    a %= m;
    while (b > 0) {
        if (b & 1) ans = modadd(ans, a, m);
        b >>= 1;
        if (b) a = modadd(a, a, m);
    }
    return ans;
}

int modpower(int a, int b, int m) {
    int ans = 1;
    a %= m;
    while (b > 0) {
        if (b & 1) ans = modmul(ans, a, m);
        a = modmul(a, a, m);
        b >>= 1;
    }
    return ans;
}

bool iscomposite(int n, int a, int d, int s) {
    int x = modpower(a, d, n);
    if (x == 1 || x == n - 1) return false;
    for (int r = 1; r < s; r++) {
        x = modmul(x, x, n);
        if (x == n - 1) return false;
    }
    return true;
}

bool millerrabin(int n) {
    if (n < 2) return false;
    for (int p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n == p) return true;
        if (n % p == 0) return false;
    }
    int d = n - 1;
    int s = 0;
    while ((d & 1) == 0) {
        d >>= 1;
        s++;
    }
    for (int a : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (iscomposite(n, a, d, s)) return false;
    }
    return true;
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

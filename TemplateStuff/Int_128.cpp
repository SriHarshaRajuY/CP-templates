#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// __int128 helpers for GCC/Clang. Useful for values above 1e18 and safe products.
// Time: O(number of digits) for input/output.
#ifdef __SIZEOF_INT128__
typedef __int128 ell;

ostream& operator<<(ostream& out, __int128_t value) {
    ostream::sentry s(out);
    if (s) {
        __uint128_t temp = value < 0 ? -value : value;
        char buffer[128];
        char* it = end(buffer);
        do {
            --it;
            *it = "0123456789"[temp % 10];
            temp /= 10;
        } while (temp != 0);
        if (value < 0) {
            --it;
            *it = '-';
        }
        int len = end(buffer) - it;
        if (out.rdbuf()->sputn(it, len) != len) out.setstate(ios_base::badbit);
    }
    return out;
}

__int128 readint128() {
    __int128 x = 0, sign = 1;
    char ch = getchar();
    while (ch < '0' || ch > '9') {
        if (ch == '-') sign = -1;
        ch = getchar();
    }
    while (ch >= '0' && ch <= '9') {
        x = x * 10 + ch - '0';
        ch = getchar();
    }
    return x * sign;
}

void printint128(ell x) {
    cerr << x;
}
#else
// This compiler does not support __int128. Most online judges using GCC/Clang do.
#endif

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

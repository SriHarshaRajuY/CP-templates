#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Double polynomial rolling hash for lowercase strings.
// substringhash(l, r) returns normalized hash of s[l..r], 0-indexed inclusive.
// Build: O(n), Query: O(number of mod primes), Memory: O(n * number of mod primes).
int modmul(int a, int b, int m) {
    a %= m;
    b %= m;
    return (((a * b) % m) + m) % m;
}

int modsub(int a, int b, int m) {
    a %= m;
    b %= m;
    return (((a - b) % m) + m) % m;
}

int modpower(int a, int b, int m) {
    int ans = 1;
    while (b > 0) {
        if (b & 1) ans = modmul(ans, a, m);
        a = modmul(a, a, m);
        b >>= 1;
    }
    return ans;
}

int modinv(int a, int m) {
    return modpower(a, m - 2, m);
}

struct hashing {
    string s;
    int n;
    int primes;
    vector<int> hashprimes = {1000000009, 100000007};
    const int base = 31;
    vector<vector<int>> hashvalues;
    vector<vector<int>> powers;
    vector<vector<int>> invpowers;

    hashing(string str) {
        primes = (int)hashprimes.size();
        hashvalues.resize(primes);
        powers.resize(primes);
        invpowers.resize(primes);
        s = str;
        n = (int)s.length();
        for (int i = 0; i < primes; i++) {
            powers[i].resize(n + 1);
            invpowers[i].resize(n + 1);
            powers[i][0] = 1;
            for (int j = 1; j <= n; j++) powers[i][j] = modmul(base, powers[i][j - 1], hashprimes[i]);
            invpowers[i][n] = modinv(powers[i][n], hashprimes[i]);
            for (int j = n - 1; j >= 0; j--) invpowers[i][j] = modmul(invpowers[i][j + 1], base, hashprimes[i]);
        }
        for (int i = 0; i < primes; i++) {
            hashvalues[i].resize(n);
            for (int j = 0; j < n; j++) {
                hashvalues[i][j] = ((s[j] - 'a' + 1LL) * powers[i][j]) % hashprimes[i];
                hashvalues[i][j] = (hashvalues[i][j] + (j > 0 ? hashvalues[i][j - 1] : 0LL)) % hashprimes[i];
            }
        }
    }

    vector<int> substringhash(int l, int r) {
        if (l > r) return vector<int>(primes, 0);
        vector<int> ans(primes);
        for (int i = 0; i < primes; i++) {
            int left = hashvalues[i][r];
            int right = l > 0 ? hashvalues[i][l - 1] : 0LL;
            ans[i] = modmul(modsub(left, right, hashprimes[i]), invpowers[i][l], hashprimes[i]);
        }
        return ans;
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

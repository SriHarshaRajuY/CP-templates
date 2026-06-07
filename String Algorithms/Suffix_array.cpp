#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Suffix array in O(n log n). Returns positions of sorted suffixes, including sentinel position.
// Input string must not contain '$'. Remove p[0] if you do not want the sentinel suffix.
void countsort(vector<int>& p, vector<int>& c) {
    int n = (int)p.size();
    vector<int> cnt(n);
    for (auto x : c) cnt[x]++;
    vector<int> nextp(n), pos(n);
    for (int i = 1; i < n; i++) pos[i] = pos[i - 1] + cnt[i - 1];
    for (auto x : p) {
        int i = c[x];
        nextp[pos[i]] = x;
        pos[i]++;
    }
    p = nextp;
}

vector<int> suffixarray(string s) {
    s += '$';
    int n = (int)s.length();
    vector<int> p(n), c(n);

    vector<pair<char, int>> a(n);
    for (int i = 0; i < n; i++) a[i] = {s[i], i};
    sort(a.begin(), a.end());
    for (int i = 0; i < n; i++) p[i] = a[i].second;
    c[p[0]] = 0;
    for (int i = 1; i < n; i++) {
        if (a[i].first == a[i - 1].first) c[p[i]] = c[p[i - 1]];
        else c[p[i]] = c[p[i - 1]] + 1;
    }

    int k = 0;
    while ((1 << k) < n) {
        for (int i = 0; i < n; i++) p[i] = (p[i] - (1 << k) + n) % n;
        countsort(p, c);
        vector<int> nextc(n);
        nextc[p[0]] = 0;
        for (int i = 1; i < n; i++) {
            pair<int, int> prev = {c[p[i - 1]], c[(p[i - 1] + (1 << k)) % n]};
            pair<int, int> now = {c[p[i]], c[(p[i] + (1 << k)) % n]};
            if (now == prev) nextc[p[i]] = nextc[p[i - 1]];
            else nextc[p[i]] = nextc[p[i - 1]] + 1;
        }
        c = nextc;
        k++;
    }
    return p;
}

void Solve(){
    string s;
    cin >> s;
    vector<int> p = suffixarray(s);
    for (int x : p) cout << x << " ";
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

#include <bits/stdc++.h>
#define int long long
using namespace std;
const int mod = (int)1e9 + 7;

// Trie for lowercase English letters 'a' to 'z'.
// addstring/search/countprefix: O(length), Memory: O(total inserted characters * alphabet).
const int letters = 26;

struct trienode {
    vector<int> next;
    int leaf = 0;
    int pass = 0;

    trienode() {
        next.resize(letters);
        fill(next.begin(), next.end(), -1);
    }
};

struct trie {
    vector<trienode> tree;

    trie() {
        tree.emplace_back();
    }

    void addstring(string& s) {
        int root = 0;
        tree[root].pass++;
        for (char c : s) {
            int idx = c - 'a';
            if (tree[root].next[idx] == -1) {
                tree[root].next[idx] = (int)tree.size();
                tree.emplace_back();
            }
            root = tree[root].next[idx];
            tree[root].pass++;
        }
        tree[root].leaf++;
    }

    int countword(string& s) {
        int root = 0;
        for (char c : s) {
            int idx = c - 'a';
            if (tree[root].next[idx] == -1) return 0;
            root = tree[root].next[idx];
        }
        return tree[root].leaf;
    }

    int countprefix(string& s) {
        int root = 0;
        for (char c : s) {
            int idx = c - 'a';
            if (tree[root].next[idx] == -1) return 0;
            root = tree[root].next[idx];
        }
        return tree[root].pass;
    }
};

trie t;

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

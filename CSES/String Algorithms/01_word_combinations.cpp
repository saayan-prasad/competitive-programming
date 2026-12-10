// CSES 1731 - Word Combinations
// Put the dictionary in a trie. dp[j] = ways to build the first j characters;
// from each start i, walk the trie along s and add dp[i - 1] at every word end.
#include <bits/stdc++.h>
using namespace std;

const int MOD = 1'000'000'007;

vector<array<int, 26>> trie;
vector<bool> isWord;

void insert(const string &w) {
    int cur = 0;
    for (char c : w) {
        int ch = c - 'a';
        if (!trie[cur][ch]) {
            trie[cur][ch] = trie.size();
            trie.push_back({});
            isWord.push_back(false);
        }
        cur = trie[cur][ch];
    }
    isWord[cur] = true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int k;
    cin >> s >> k;
    int n = s.size();
    trie.assign(1, {});
    isWord.assign(1, false);
    for (int i = 0; i < k; i++) {
        string w;
        cin >> w;
        insert(w);
    }

    vector<int> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; i++) {
        if (!dp[i - 1]) continue;
        int cur = 0;
        for (int j = i; j <= n; j++) {
            cur = trie[cur][s[j - 1] - 'a'];
            if (!cur) break;
            if (isWord[cur]) dp[j] = (dp[j] + dp[i - 1]) % MOD;
        }
    }
    cout << dp[n] << '\n';
}

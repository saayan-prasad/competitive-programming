// CSES 3421 - Distinct Values Subsequences
// Each value with frequency c can be skipped or taken from one of c positions,
// so the answer is prod(c + 1) - 1 (minus the empty subsequence).
#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1'000'000'007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    map<int, long long> freq;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        freq[x]++;
    }
    long long ans = 1;
    for (auto &[value, c] : freq) ans = ans * (c + 1) % MOD;
    cout << (ans - 1 + MOD) % MOD << '\n';
}

// CSES 2428 - Distinct Values Subarrays II
// Sliding window: for each right end, shrink from the left until at most k
// distinct values remain; every left end in the window is valid.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> x(n + 1);
    for (int i = 1; i <= n; i++) cin >> x[i];

    map<int, int> freq;
    int distinct = 0, l = 1;
    long long count = 0;
    for (int r = 1; r <= n; r++) {
        if (++freq[x[r]] == 1) distinct++;
        while (distinct > k) {
            if (--freq[x[l]] == 0) distinct--;
            l++;
        }
        count += r - l + 1;
    }
    cout << count << '\n';
}

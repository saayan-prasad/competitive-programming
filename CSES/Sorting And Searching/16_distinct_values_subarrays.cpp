// CSES 3420 - Distinct Values Subarrays
// For each right end i, the valid left ends start just after the last repeat
// seen so far, so i - start + 1 subarrays end at i.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    map<int, int> lastSeen;
    long long total = 0;
    int start = 0;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        auto it = lastSeen.find(x);
        if (it != lastSeen.end()) start = max(start, it->second + 1);
        lastSeen[x] = i;
        total += i - start + 1;
    }
    cout << total << '\n';
}

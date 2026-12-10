// CSES 3314 - Mountain Range
// Sweep peaks tallest first. When a peak is processed, the set holds exactly
// the peaks at least as tall as it, so its nearest taller neighbour on each
// side is one step away in that set; the answer is one more than the better.
// Equal heights are handled as a group: all read the set before any joins it.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<int, int>> peak(n + 2);          // (height, position)
    for (int i = 1; i <= n; i++) {
        cin >> peak[i].first;
        peak[i].second = i;
    }
    peak[0] = {INT_MAX, 0};                      // sentinels taller than anything,
    peak[n + 1] = {INT_MAX, n + 1};              // so lookups never fall off the ends
    sort(peak.begin(), peak.end(), greater<>());

    vector<int> dp(n + 2, 0);
    set<int> placed{peak[0].second, peak[1].second};

    for (int i = 2; i < n + 2; ) {
        int j = i;
        while (j < n + 2 && peak[j].first == peak[i].first) {
            auto hi = placed.lower_bound(peak[j].second);
            auto lo = prev(hi);
            dp[peak[j].second] = max(dp[*hi], dp[*lo]) + 1;
            j++;
        }
        for (int k = i; k < j; k++) placed.insert(peak[k].second);
        i = j;
    }

    cout << *max_element(dp.begin(), dp.end()) << '\n';
}

// CSES 1140 - Projects
// Weighted interval scheduling. Sort by end day; dp[i] = best reward using the
// first i projects, either skipping project i or taking it and jumping back to
// the last project that finishes strictly before it starts.
#include <bits/stdc++.h>
using namespace std;

struct Project {
    int start, end;
    long long reward;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Project> p(n);
    for (Project &q : p) cin >> q.start >> q.end >> q.reward;
    sort(p.begin(), p.end(),
         [](const Project &a, const Project &b) { return a.end < b.end; });

    vector<int> ends(n);
    for (int i = 0; i < n; i++) ends[i] = p[i].end;

    vector<long long> dp(n + 1, 0);
    for (int i = 0; i < n; i++) {
        int j = upper_bound(ends.begin(), ends.begin() + i, p[i].start - 1) - ends.begin();
        dp[i + 1] = max(dp[i], dp[j] + p[i].reward);
    }

    cout << dp[n] << '\n';
}

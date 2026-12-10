// CodeChef INOI1901 - Processor Scheduling (INOI 2019, problem 1)
// Sort the second kind of job by deadline. dp[i][j] = earliest time to finish the
// first i jobs of the first kind and the first j of the second, kept as a single
// rolling row. A second-kind job must start by its deadline t[j] and cannot
// finish before t[j].
#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int tests;
    cin >> tests;
    while (tests--) {
        int n, m;
        cin >> n >> m;
        vector<long long> q(n + 1);
        for (int i = 1; i <= n; i++) cin >> q[i];
        vector<pair<long long, long long>> jobs(m + 1);  // (deadline, length)
        for (int j = 1; j <= m; j++) cin >> jobs[j].second;
        for (int j = 1; j <= m; j++) cin >> jobs[j].first;
        sort(jobs.begin() + 1, jobs.end());
        vector<long long> deadline(m + 1), length(m + 1);
        for (int j = 1; j <= m; j++) deadline[j] = jobs[j].first, length[j] = jobs[j].second;

        // dp[i][j] only needs dp[i-1][j] and dp[i][j-1], so one row is enough:
        // before updating, row[j] still holds the value from row i - 1.
        vector<long long> row(m + 1, INF);
        for (int i = 0; i <= n; i++) {
            for (int j = 0; j <= m; j++) {
                if (i + j == 0) {
                    row[0] = 0;
                    continue;
                }
                long long best = INF;
                if (i && row[j] != INF) best = min(best, row[j] + q[i]);
                if (j && row[j - 1] != INF && row[j - 1] <= deadline[j])
                    best = min(best, max(deadline[j], row[j - 1] + length[j]));
                row[j] = best;
            }
        }
        long long ans = row[m];
        cout << (ans == INF ? -1 : ans) << '\n';
    }
}

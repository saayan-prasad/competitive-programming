// CodeChef SINGTOUR - Singing Tournament (ZCO 2019, problem 1)
// A singer beats every singer whose range lies inside theirs. Ranks of lower
// bounds (ascending) and of upper bounds (descending) give, for each singer,
// how many others start higher and how many end lower; their sum is the score.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<pair<long long, int>> lo(n), hi(n);
        for (int i = 0; i < n; i++) {
            cin >> lo[i].first >> hi[i].first;
            lo[i].second = hi[i].second = i;
        }
        sort(lo.begin(), lo.end());
        sort(hi.rbegin(), hi.rend());

        vector<long long> score(n, 0);
        for (int i = 0; i < n; i++) {
            score[lo[i].second] += n - 1 - i;
            score[hi[i].second] += n - 1 - i;
        }
        for (long long s : score) cout << s << ' ';
        cout << '\n';
    }
}

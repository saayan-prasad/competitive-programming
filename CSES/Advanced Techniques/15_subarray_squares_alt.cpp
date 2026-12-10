// CSES 2086 - Subarray Squares (alternative, earlier accepted version)
// Same DP as 15_subarray_squares.cpp, dp[j][d] = min over i of
// dp[j-1][i-1] + (sum of a[i..d])^2, but solved with divide-and-conquer
// optimisation: the best split point is monotone in d, so each layer is
// O(n log n).
#include <bits/stdc++.h>
using namespace std;

const long long INF = 1e17;

int n, k;
vector<long long> s;           // prefix sums
vector<long long> prevDp, dp;  // layers j - 1 and j

// Fill dp[l..r], knowing the best start index lies in [optl, optr].
void compute(int l, int r, int optl, int optr) {
    if (l > r) return;
    int d = (l + r) / 2;
    pair<long long, int> best = {INF, -1};
    for (int i = optl; i <= min(d, optr); i++) {
        long long sum = s[d] - s[i - 1];
        best = min(best, {sum * sum + prevDp[i - 1], i});
    }
    dp[d] = best.first;
    compute(l, d - 1, optl, best.second);
    compute(d + 1, r, best.second, optr);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;
    s.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> s[i];
        s[i] += s[i - 1];
    }

    prevDp.assign(n + 1, INF);
    prevDp[0] = 0;
    dp.assign(n + 1, INF);
    for (int j = 1; j <= k; j++) {
        dp[0] = INF;
        compute(1, n, 1, n);
        swap(prevDp, dp);
    }
    cout << prevDp[n] << '\n';
}

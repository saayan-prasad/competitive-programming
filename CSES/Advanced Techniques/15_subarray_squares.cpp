// CSES 2086 - Subarray Squares
// dp[j][i] = min over x of dp[j-1][x] + (s[i] - s[x])^2, with s = prefix sums.
// Expanding gives s[i]^2 + min(-2 s[x] * s[i] + s[x]^2 + dp[j-1][x]), a minimum
// of lines evaluated at s[i]: a convex hull trick with decreasing slopes and
// increasing queries, so each layer is O(n).
// (See 15_subarray_squares_alt.cpp for a divide-and-conquer DP version.)
#include <bits/stdc++.h>
using namespace std;

// Lower envelope of lines y = m*x + c, added in decreasing slope order.
// Each entry stores the line and the first integer x where it becomes optimal.
struct ConvexHullTrick {
    struct Line {
        long long m, c;
        // First integer x at which this line is <= other (this has smaller slope).
        long long intersect(const Line &o) const { return (c - o.c + o.m - m - 1) / (o.m - m); }
        long long eval(long long x) const { return m * x + c; }
    };
    deque<pair<Line, long long>> hull;

    void insert(long long m, long long c) {
        Line nl{m, c};
        while (!hull.empty()) {
            const Line &last = hull.back().first;
            long long from = hull.back().second;
            if (nl.m == last.m) {
                if (nl.c > last.c) return;  // never better than the existing line
            } else if (nl.intersect(last) > from) {
                break;
            }
            hull.pop_back();
        }
        long long from = hull.empty() ? 0 : nl.intersect(hull.back().first);
        hull.push_back({nl, from});
    }
    // Queries must come in non-decreasing x.
    long long query(long long x) {
        while (hull.size() > 1 && hull[1].second <= x) hull.pop_front();
        return hull.front().first.eval(x);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const long long UNREACHABLE = 1e8 + 1;
    int n, k;
    cin >> n >> k;
    vector<long long> s(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> s[i];
        s[i] += s[i - 1];
    }

    vector<long long> prev(n + 1, UNREACHABLE), cur(n + 1);
    prev[0] = 0;
    for (int j = 1; j <= k; j++) {
        ConvexHullTrick cht;
        for (int i = 0; i <= n; i++)
            if (prev[i] != UNREACHABLE) cht.insert(-2 * s[i], s[i] * s[i] + prev[i]);
        cur[0] = 0;
        for (int i = 1; i <= n; i++) cur[i] = s[i] * s[i] + cht.query(s[i]);
        swap(prev, cur);
    }
    cout << prev[n] << '\n';
}

// CSES 1664 - Movie Festival Queries
// Greedy plus binary lifting. `earliest` is a sparse table over start times
// giving, for any window of start times, the movie that finishes soonest --
// the greedy choice. `jump[i][j]` then chains 2^(j-1) of those greedy hops, so
// each query counts its movies in O(log n) rather than walking them one by one.
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 200'000 + 10;
const int TIME = 1'000'000 + 10;
const int LOG = 22;

int n, q;
int start[MAXN], finish[MAXN];
pair<int, int> earliest[TIME][LOG];   // (finish time, movie index)
int jump[MAXN][LOG];
int lg[TIME];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    lg[1] = 0;
    for (int i = 2; i < TIME; i++) lg[i] = lg[i >> 1] + 1;

    cin >> n >> q;
    for (int i = 0; i < n; i++) cin >> start[i] >> finish[i];

    // index n is the "no such movie" sentinel, and never beats a real movie
    for (int i = 0; i < TIME; i++)
        for (int j = 0; j < LOG; j++) {
            earliest[i][j] = {TIME, n};
            if (i < MAXN) jump[i][j] = n;
        }

    for (int i = 0; i < n; i++)
        earliest[start[i]][0] = min(earliest[start[i]][0], {finish[i], i});
    for (int j = 1; j < LOG; j++)
        for (int i = 0, half = (1 << (j - 1)); i < TIME; i++, half++)
            earliest[i][j] = min(earliest[i][j - 1],
                                 half < TIME ? earliest[half][j - 1] : earliest[i][j - 1]);

    auto bestIn = [&](int lo, int hi) {                // over start times [lo, hi]
        int k = lg[hi - lo + 1];
        return min(earliest[lo][k], earliest[hi - (1 << k) + 1][k]).second;
    };

    for (int i = 0; i < n; i++) {
        jump[i][0] = i;
        jump[i][1] = bestIn(finish[i], TIME - 5);      // the next movie after i
    }
    for (int j = 2; j < LOG; j++)
        for (int i = 0; i < n; i++) jump[i][j] = jump[jump[i][j - 1]][j - 1];

    while (q--) {
        int a, b;
        cin >> a >> b;
        int cur = bestIn(a, b);
        if (cur == n) {
            cout << 0 << '\n';
            continue;
        }
        int ans = finish[cur] <= b;
        for (int j = LOG - 1; j > 0; j--)
            if (jump[cur][j] < n && finish[jump[cur][j]] <= b) {
                cur = jump[cur][j];
                ans += 1 << (j - 1);
            }
        cout << ans << '\n';
    }
}

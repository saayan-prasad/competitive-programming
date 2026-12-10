// CodeChef ZCO22001 - Vacation (ZCO 2022, problem 1)
// 2D prefix sums: a query rectangle answers 1 exactly when its sum equals its
// area, i.e. every cell in it is 1.
// (Your two accepted versions, Java and C++, use this same method.)
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<long long>> sum(n + 1, vector<long long>(m + 1, 0));
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++) {
            long long c;
            cin >> c;
            sum[i][j] = sum[i - 1][j] + sum[i][j - 1] - sum[i - 1][j - 1] + c;
        }

    int q;
    cin >> q;
    while (q--) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        long long inside = sum[c][d] - sum[c][b - 1] - sum[a - 1][d] + sum[a - 1][b - 1];
        cout << (inside == (long long)(c - a + 1) * (d - b + 1) ? 1 : 0) << '\n';
    }
}

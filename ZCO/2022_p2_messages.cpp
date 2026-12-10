// CodeChef ZCO22002 - Messages (ZCO 2022, problem 2)
// For each column, the "common" value must occur in exactly half of the m rows.
// Marking each cell as differing from its column's common value turns every row
// into an n-bit mask; all masks 0..m-1 must appear. If so, report the rows whose
// every value occurs exactly m/2 times in its column.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, m;
        cin >> n >> m;
        vector<vector<int>> a(m, vector<int>(n));
        for (auto &row : a)
            for (auto &x : row) cin >> x;

        vector<vector<int>> freq(n, vector<int>(n + 1, 0));
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) freq[j][a[i][j]]++;

        // common[j] = the (last) value occurring exactly m/2 times in column j
        vector<int> common(n, -1);
        for (int j = 0; j < n; j++)
            for (int v = 0; v <= n; v++)
                if (freq[j][v] == m / 2) common[j] = v;

        bool ok = find(common.begin(), common.end(), -1) == common.end();
        if (ok) {
            vector<bool> seen(m, false);
            for (int i = 0; i < m; i++) {
                int mask = 0;
                for (int j = 0; j < n; j++)
                    if (a[i][j] != common[j]) mask |= 1 << j;
                seen[mask] = true;
            }
            ok = find(seen.begin(), seen.end(), false) == seen.end();
        }
        if (!ok) {
            cout << 0 << "\n\n";
            continue;
        }

        vector<int> rows;
        for (int i = 0; i < m; i++) {
            bool all = true;
            for (int j = 0; j < n; j++)
                if (freq[j][a[i][j]] != m / 2) all = false;
            if (all) rows.push_back(i);
        }
        cout << rows.size() << '\n';
        for (int r : rows) cout << r << ' ';
        cout << '\n';
    }
}

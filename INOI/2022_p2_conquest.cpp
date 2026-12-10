// CodeChef INOI2202 - Conquest (INOI 2022, problem 2)
// Path queries on a tree answered with binary lifting. For each vertex x and
// jump 2^j, dp[x][j][s] stores the best value on the path from x up to (but not
// including) its 2^j-th ancestor, for each of 4 states s = (end bit, start bit)
// describing whether the two boundary vertices are taken. Two adjacent path
// pieces are joined with `join`, which either takes the shared vertex once
// (subtracting its double-counted value) or leaves it out.
// (Your two accepted versions differ only in writing `join` as a loop or
// unrolled.)
#include <bits/stdc++.h>
using namespace std;

const int N = 500'010;
const int LOG = 20;

int n, q;
long long v[N];
int up[N][LOG], depth[N];
long long dp[N][LOG][4];
vector<int> adj[N];

using State = array<long long, 4>;

// Join a lower piece `lo` with the piece above it that starts at `mid`.
State join(const State &lo, const long long *hi, int mid) {
    State out;
    for (int x = 0; x < 4; x++) {
        int dn = x & 2, upBit = x & 1;
        out[x] = max(lo[dn + 1] + hi[upBit + 2] - v[mid], lo[dn] + hi[upBit]);
    }
    return out;
}

void dfs(int x) {
    int p = up[x][0];
    dp[x][0][0] = 0;
    dp[x][0][1] = v[p];
    dp[x][0][2] = v[x];
    dp[x][0][3] = max(v[x], v[p]);
    for (int y : adj[x]) {
        if (y == p) continue;
        up[y][0] = x;
        depth[y] = depth[x] + 1;
        dfs(y);
    }
}

void precompute() {
    for (int j = 0; j < LOG; j++) up[1][j] = 1;
    depth[1] = 0;
    dfs(1);
    for (int j = 1; j < LOG; j++) {
        for (int i = 1; i <= n; i++) {
            int mid = up[i][j - 1];
            up[i][j] = up[mid][j - 1];
            State lo = {dp[i][j - 1][0], dp[i][j - 1][1], dp[i][j - 1][2], dp[i][j - 1][3]};
            State joined = join(lo, dp[mid][j - 1], mid);
            for (int x = 0; x < 4; x++) dp[i][j][x] = joined[x];
        }
    }
}

State load(int x, int j) { return {dp[x][j][0], dp[x][j][1], dp[x][j][2], dp[x][j][3]}; }

long long query(int a, int b) {
    if (a == b) return v[a];
    if (depth[a] > depth[b]) swap(a, b);

    State left{}, right{};
    bool hasLeft = false, hasRight = false;
    // Lift b to a's depth, accumulating its side of the path.
    int diff = depth[b] - depth[a];
    for (int j = LOG - 1; j >= 0; j--) {
        if (!(diff >> j & 1)) continue;
        right = hasRight ? join(right, dp[b][j], b) : load(b, j);
        hasRight = true;
        b = up[b][j];
    }
    if (a == b) return *max_element(right.begin(), right.end());

    // Lift both until just below the LCA, then one final step (j = 0) each.
    bool last = false;
    for (int j = LOG - 1; j >= -1; j--) {
        if (j != -1 && up[a][j] == up[b][j]) continue;
        if (j == -1) last = true, j = 0;
        left = hasLeft ? join(left, dp[a][j], a) : load(a, j);
        hasLeft = true;
        a = up[a][j];
        right = hasRight ? join(right, dp[b][j], b) : load(b, j);
        hasRight = true;
        b = up[b][j];
        if (last) break;
    }
    // a is now the LCA: join the two sides through it.
    return max(max(left[1], left[3]) + max(right[1], right[3]) - v[a],
               max(left[0], left[2]) + max(right[0], right[2]));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    for (int i = 1; i <= n; i++) cin >> v[i];
    for (int i = 1; i < n; i++) {
        int a, b;
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    precompute();
    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << query(a, b) << '\n';
    }
}

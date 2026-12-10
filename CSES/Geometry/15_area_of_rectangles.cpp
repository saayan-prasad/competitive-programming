// CSES 1741 - Area of Rectangles
// Sweep over x, one column of unit cells at a time. A lazy segment tree over y
// stores how many rectangles cover each cell as (minimum, count of minimum), so
// the number of covered cells in a column is size - (count of zeros).
// Each rectangle covers columns x1..x2-1 and rows y1..y2-1; coordinates are
// shifted by 1e6 to be non-negative. Between consecutive events the current
// column count is multiplied by the number of columns it applies to.
#include <bits/stdc++.h>
using namespace std;

const int OFFSET = 1'000'000;
const int SPAN = 2'000'010;

struct SegTree {
    int n;
    vector<pair<long long, long long>> node;  // (min cover, cells at min)
    vector<long long> lazy;

    SegTree(int m) {
        n = 1;
        while (n < m) n *= 2;
        node.assign(2 * n, {0, 1});
        lazy.assign(2 * n, 0);
        for (int i = n - 1; i > 0; i--) pull(i);
    }
    void pull(int x) {
        node[x] = min(node[2 * x], node[2 * x + 1]);
        if (node[2 * x].first == node[2 * x + 1].first)
            node[x].second = node[2 * x].second + node[2 * x + 1].second;
    }
    void apply(int x, long long v) {
        node[x].first += v;
        lazy[x] += v;
    }
    void push(int x) {
        if (x < n) {
            apply(2 * x, lazy[x]);
            apply(2 * x + 1, lazy[x]);
        }
        lazy[x] = 0;
    }
    void add(int x, int lx, int rx, int l, int r, int v) {
        push(x);
        if (r < lx || rx < l) return;
        if (l <= lx && rx <= r) {
            apply(x, v);
            return;
        }
        int mid = (lx + rx) / 2;
        add(2 * x, lx, mid, l, r, v);
        add(2 * x + 1, mid + 1, rx, l, r, v);
        pull(x);
    }
    void add(int l, int r, int v) { add(1, 0, n - 1, l, r, v); }
    // Cells covered at least once (assumes some cell is uncovered, so min = 0).
    long long covered() {
        push(1);
        return n - node[1].second;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    struct Rect { int x1, x2, y1, y2; };  // inclusive cell ranges
    vector<Rect> rect(n);
    for (auto &r : rect) {
        cin >> r.x1 >> r.y1 >> r.x2 >> r.y2;
        r.x2--, r.y2--;
        r.x1 += OFFSET, r.x2 += OFFSET, r.y1 += OFFSET, r.y2 += OFFSET;
    }

    vector<int> byStart(n), byEnd(n);
    iota(byStart.begin(), byStart.end(), 0);
    iota(byEnd.begin(), byEnd.end(), 0);
    sort(byStart.begin(), byStart.end(), [&](int i, int j) { return rect[i].x1 < rect[j].x1; });
    sort(byEnd.begin(), byEnd.end(), [&](int i, int j) { return rect[i].x2 < rect[j].x2; });

    SegTree tree(SPAN);
    long long area = 0;
    int si = 0, ei = 0;
    bool started = false;
    int lastX = 0;
    bool lastWasEnd = false;  // last event removed coverage after column lastX
    for (int step = 0; step < 2 * n; step++) {
        bool takeEnd = si == n || (ei < n && rect[byStart[si]].x1 > rect[byEnd[ei]].x2);
        if (takeEnd) {
            const Rect &r = rect[byEnd[ei++]];
            // Columns lastX..r.x2 (or lastX+1..r.x2) use the current coverage.
            if (started) area += tree.covered() * (r.x2 - lastX + (lastWasEnd ? 0 : 1));
            lastX = r.x2;
            lastWasEnd = true;
            tree.add(r.y1, r.y2, -1);
        } else {
            const Rect &r = rect[byStart[si++]];
            // Columns before r.x1 use the current coverage.
            if (started) area += tree.covered() * (r.x1 - lastX - (lastWasEnd ? 1 : 0));
            lastX = r.x1;
            lastWasEnd = false;
            tree.add(r.y1, r.y2, 1);
        }
        started = true;
    }
    cout << area << '\n';
}

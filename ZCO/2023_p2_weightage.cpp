// CodeChef ZCO23002 - Weightage (ZCO 2023, problem 2)
// Each student i scores (A - B) * r + 100 * B at weight r, a line in r. Build the
// upper envelope of the lines (sorted by slope, then intercept), recording the r
// from which each line wins, then keep only the lines that win somewhere in
// [0, 100] and print their indices. Ties count, so a line that is maximal at a
// single point (several lines meeting there) is kept. Crossing points are
// compared as exact fractions.
//
// Note: scores 93/100 on CodeChef. The only failing case is test #63 (subtask 8),
// a one-student test whose expected answer is wrong: with one student, that
// student always wins, so the correct output is "1" then "1". This solution
// matched an exact brute force on every input tried, so the test, not the code,
// is at fault. An accepted solution that works around the bad test (its comment
// says "tc 63 is incorrect"): https://www.codechef.com/viewsolution/1117623885
#include <bits/stdc++.h>
using namespace std;

struct Line {
    long long m, c;
    bool operator<(const Line &o) const { return tie(m, c) < tie(o.m, o.c); }
};

// num / den with den > 0. |num| <= ~1e9 and den <= ~2e7, so products fit in 64 bits.
struct Frac {
    long long num, den;
    bool operator<(const Frac &o) const { return num * o.den < o.num * den; }
    bool operator<=(const Frac &o) const { return num * o.den <= o.num * den; }
};

// x where lines a and b cross (b.m > a.m).
Frac intersect(const Line &a, const Line &b) { return {a.c - b.c, b.m - a.m}; }

struct Entry {
    Line line;
    Frac from;  // the line wins from here on
    int idx;
};
deque<Entry> hull;

// Does `nx` make the last line useless (it wins from before `from` on)?
bool dominates(const Line &nx, const Line &last, const Frac &from) {
    if (nx.m == last.m) return nx.c > last.c;
    return intersect(last, nx) < from;
}

void insert(const Line &nx, int idx) {
    while (!hull.empty() && dominates(nx, hull.back().line, hull.back().from)) hull.pop_back();
    if (hull.empty()) {
        hull.push_back({nx, {0, 1}, idx});
        return;
    }
    const Entry &last = hull.back();
    Frac from = (nx.m != last.line.m) ? intersect(last.line, nx) : last.from;
    hull.push_back({nx, from, idx});
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long p;
    cin >> n >> p;
    vector<Line> lines(n);
    for (auto &l : lines) {
        long long A, B;
        cin >> A >> B;
        l = {A - B, 100 * B};
    }
    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int l, int r) { return lines[l] < lines[r]; });
    for (int i : order) insert(lines[i], i);

    // Drop lines that only win before 0 or after 100.
    const Frac zero{0, 1}, hundred{100, 1};
    while (hull.size() > 1 && hull[0].from < hull[1].from && hull[1].from <= zero) hull.pop_front();
    while (hull.size() > 1 && hundred < hull.back().from) hull.pop_back();

    vector<int> ans;
    for (auto &e : hull) ans.push_back(e.idx + 1);
    sort(ans.begin(), ans.end());
    cout << ans.size() << '\n';
    for (int x : ans) cout << x << ' ';
    cout << '\n';
}

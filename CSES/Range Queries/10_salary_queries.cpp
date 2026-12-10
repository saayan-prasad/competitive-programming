// CSES 1144 - Salary Queries
// An order-statistics tree over (salary, employee) pairs. Counting salaries in
// [a,b] is the difference of two order_of_key calls; pairing each salary with
// its employee id keeps duplicates distinct so nothing collapses in the set.
#include <bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
using namespace std;
using namespace __gnu_pbds;

using Pair = pair<int, int>;
using OrderedSet = tree<Pair, null_type, less<Pair>, rb_tree_tag,
                        tree_order_statistics_node_update>;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> salary(n + 1);
    OrderedSet s;
    for (int i = 1; i <= n; i++) {
        cin >> salary[i];
        s.insert({salary[i], i});
    }

    while (q--) {
        char type;
        cin >> type;
        if (type == '!') {
            int k, x;
            cin >> k >> x;
            s.erase({salary[k], k});
            salary[k] = x;
            s.insert({salary[k], k});
        } else {
            int a, b;
            cin >> a >> b;
            // Employee ids are at most n, so {v, n + 1} sits just past every
            // pair with salary v -- giving a clean "count of salaries <= v".
            cout << s.order_of_key({b, n + 1}) - s.order_of_key({a - 1, n + 1}) << '\n';
        }
    }
}

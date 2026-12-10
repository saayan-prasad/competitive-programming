// CSES 1094 - Increasing Array
// Greedy: whenever a value drops below the running maximum, raise it to that
// maximum and pay the difference.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    long long moves = 0, prev = -1;
    while (n--) {
        long long cur;
        cin >> cur;
        if (cur < prev) moves += prev - cur;
        else prev = cur;
    }
    cout << moves << '\n';
}

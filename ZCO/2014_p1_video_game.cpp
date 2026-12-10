// CodeChef ZCO14001 - Video Game (ZCO 2014, problem 1)
// Straight simulation of the crane: 1 = left, 2 = right, 3 = pick up, 4 = drop,
// 0 = stop. Invalid commands are ignored.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long maxHeight;
    cin >> n >> maxHeight;
    vector<long long> h(n);
    for (auto &x : h) cin >> x;

    bool holding = false;
    int pos = 0, cmd;
    while (cin >> cmd && cmd != 0) {
        if (cmd == 1 && pos != 0) pos--;
        else if (cmd == 2 && pos != n - 1) pos++;
        else if (cmd == 3 && !holding && h[pos] != 0) holding = true, h[pos]--;
        else if (cmd == 4 && holding && h[pos] < maxHeight) holding = false, h[pos]++;
    }
    for (long long x : h) cout << x << ' ';
    cout << '\n';
}

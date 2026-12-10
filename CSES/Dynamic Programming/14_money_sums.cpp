// CSES 1745 - Money Sums
// Subset sums as a bitset: shifting by a coin and OR-ing back in marks every
// sum reachable with that coin added, all sums in one word-parallel step.
#include <bits/stdc++.h>
using namespace std;

const int MAXSUM = 100'000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    bitset<MAXSUM + 1> reachable;
    reachable[0] = 1;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        reachable |= reachable << x;
    }
    reachable[0] = 0;   // the empty subset is not a reportable sum

    cout << reachable.count() << '\n';
    for (int s = 1; s <= MAXSUM; s++)
        if (reachable[s]) cout << s << ' ';
    cout << '\n';
}

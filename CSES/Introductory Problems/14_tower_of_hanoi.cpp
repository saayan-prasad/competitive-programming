// CSES 2165 - Tower of Hanoi
// Classic recursion: move n-1 disks to the spare peg, move the largest, then
// move the n-1 disks on top of it. 2^n - 1 moves in total.
#include <bits/stdc++.h>
using namespace std;

void hanoi(int n, int from, int to) {
    int spare = 6 - from - to;
    if (n > 1) hanoi(n - 1, from, spare);
    cout << from << ' ' << to << '\n';
    if (n > 1) hanoi(n - 1, spare, to);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cout << (1 << n) - 1 << '\n';
    hanoi(n, 1, 3);
}

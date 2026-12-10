// CSES 1098 - Nim Game II
// Removing 1-3 sticks: a heap's Grundy value is heap % 4, so XOR those.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, x = 0;
        cin >> n;
        while (n--) {
            int heap;
            cin >> heap;
            x ^= heap % 4;
        }
        cout << (x ? "first" : "second") << '\n';
    }
}

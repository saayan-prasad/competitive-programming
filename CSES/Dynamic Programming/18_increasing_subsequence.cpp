// CSES 1145 - Increasing Subsequence
// Patience sorting: tail[k] = smallest possible last element of an increasing
// subsequence of length k+1. Each value either extends the longest run or
// replaces the first tail it can beat, so the length is tail.size().
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> tail;
    for (int i = 0; i < n; i++) {
        int v;
        cin >> v;
        auto it = lower_bound(tail.begin(), tail.end(), v);
        if (it == tail.end()) tail.push_back(v);
        else *it = v;
    }

    cout << tail.size() << '\n';
}

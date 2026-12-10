// CSES 1069 - Repetitions
// Single pass, tracking the length of the current run of equal characters.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int best = 1, run = 1;
    for (size_t i = 1; i < s.size(); i++) {
        run = (s[i] == s[i - 1]) ? run + 1 : 1;
        best = max(best, run);
    }
    cout << best << '\n';
}

// CSES 1755 - Palindrome Reorder
// At most one letter may occur an odd number of times; it goes in the middle,
// and every other letter is split evenly between the two ends.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int cnt[26] = {};
    for (char c : s) cnt[c - 'A']++;

    int odd = -1;
    for (int i = 0; i < 26; i++) {
        if (cnt[i] & 1) {
            if (odd != -1) {
                cout << "NO SOLUTION\n";
                return 0;
            }
            odd = i;
        }
    }

    deque<char> ans;
    if (odd != -1) ans.insert(ans.end(), cnt[odd], 'A' + odd);
    for (int i = 0; i < 26; i++) {
        if (i == odd) continue;
        for (int j = 0; j < cnt[i] / 2; j++) {
            ans.push_back('A' + i);
            ans.push_front('A' + i);
        }
    }
    cout << string(ans.begin(), ans.end()) << '\n';
}

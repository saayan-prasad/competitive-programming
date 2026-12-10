// CSES 1164 - Room Allocation
// Process customers by arrival. Keep (departure day, room) of occupied rooms in a
// set; reuse the room whose guest left most recently before this arrival, or
// open a new room.
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<array<int, 3>> guests(n);  // arrival, departure, index
    for (int i = 0; i < n; i++) {
        cin >> guests[i][0] >> guests[i][1];
        guests[i][2] = i;
    }
    sort(guests.begin(), guests.end());

    set<pair<int, int>> rooms;  // (departure, room)
    int nextRoom = 1;
    vector<int> roomOf(n);
    for (auto [a, b, idx] : guests) {
        auto it = rooms.lower_bound({a, 0});
        int room;
        if (it == rooms.begin()) {
            room = nextRoom++;
        } else {
            --it;
            room = it->second;
            rooms.erase(it);
        }
        rooms.insert({b, room});
        roomOf[idx] = room;
    }

    cout << rooms.size() << '\n';
    for (int r : roomOf) cout << r << ' ';
    cout << '\n';
}

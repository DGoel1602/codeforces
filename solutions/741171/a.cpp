#include <bits/stdc++.h>
using namespace std;

void solve() {
    string s; cin >> s;
    int x = 0, y = 0;
    for(char c : s) {
        if(c == '1') x++;
        else y++;
    }
    
    x /= 2;
    for(int i = 0; i < x+y; i++) cout << 1;
    cout << ' ' << 1;
    for(int i = 0; i < x-1; i++) cout << 0;
    cout << 1 << '\n';
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}

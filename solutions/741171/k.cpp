#include <bits/stdc++.h>
using namespace std;

void solve() {
    int n; cin >> n;
    int odd = 0;
    for(int i = 0; i < n; i++) {
        int a, b;
        cin >> a >> b;
        odd += (a+b) % 2;
    }
    
    vector<int> lose = {0, 2, 1};
    if((odd % 3) == lose[n % 3]) cout << "Ben\n";
    else cout << "Nic\n";
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}

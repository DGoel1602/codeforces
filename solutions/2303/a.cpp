#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define int ll
using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int, int>;
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i < b; ++i)

void solve() {
	string s; cin >> s;
	int cur = 1;
	if(s.back() == 'L') return void(cout << "-1\n");
	for(int i = s.size()-1; i>=0; i--) {
		char c = s[i];
		if(c == 'S') cur = cur*2+1;
		else cur++;
	}
	if(cur) cout << cur << '\n';
	else cout << "-1\n";
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

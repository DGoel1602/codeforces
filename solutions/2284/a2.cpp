#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int, int>;
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i < b; ++i)

void solve() {
	int n; cin >> n;
	vi cnt(25);
	int tot = 0;
	for(int i = 0; i<n; i++) { int x; cin >> x; cnt[x]++; tot += (1 << x); }
	int ideal = tot/2;
	for(int i = 24; i>=0; i--) {
		while(cnt[i] && ideal >= (1 << i)) cnt[i]--, ideal -= (1 << i);
	}
	ll make = tot/2-ideal;
	cout << make*(tot-make) << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

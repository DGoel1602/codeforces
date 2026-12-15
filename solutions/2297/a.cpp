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
	int n, y; cin >> n >> y;
	vi a(n);
	for(int &x: a) cin >> x;

	for(int i = 0; i<n; i++) {
		vi b;
		for(int j = 0; j<=i; j++) b.push_back(a[j]);
		int tb = 0;
		for(int j = 0; j<=sz(b); j++) {
			vi c;
			for(int k = 0; k<j; k++) c.push_back(b[k]);
			c.push_back(y);
			for(int k = j; k<sz(b); k++) c.push_back(b[k]);

			int res = 0, mx = 0;
			for(int x: c) mx = max(mx, x), res += mx;
			tb = max(tb, res);
		}
		cout << tb << ' ';
	}
	cout << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

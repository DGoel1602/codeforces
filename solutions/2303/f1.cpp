#include <algorithm>
#include <bits/stdc++.h>
#include <numeric>
using namespace std;

using ll = long long;
#define int __int128_t
using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int, int>;
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i < b; ++i)

void solve() {
	ll n; cin >> n;
	vector<ll> _(n);
	for(ll &x: _) cin >> x;
	vi a(n-2);
	for(int &x: a) {
		ll b; cin >> b;
		x = b;
	}
	vi pref = {0};
	for(int x: a) pref.push_back(pref.back() + x);
	vi pref2 = {0};
	for(int x: pref) pref2.push_back(pref2.back() + x);
	swap(a, pref2);

	int lo = -3-((double)a.back()/(n-1));
	int hi = 3 + 1-((double)a.back()/(n-1));
	for(int x = lo; x<=hi; x++) {
		vi c(a);
		for(int i = 0; i<n; i++) c[i] = c[i] + i*x;
		int b = 1 - *min_element(all(c));
		for(int &x: c) x += b;
		vi exists(n+1);
		for(int x: c) if(x <= n) exists[x] = 1;
		if(accumulate(all(exists), 0LL) == n) {
			for(int x: c) cout << (ll)x << " ";
			cout << '\n';
			return;
		}
	}
	return void(cout << "-1\n");
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	ll t; cin >> t;
	while(t--) solve();
}

#include <algorithm>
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

const ll mod = 998244353;

ll modpow(ll b, ll e) {
	ll res = 1;
	for(; e; b=(b*b)%mod, e/=2)
		if(e & 1) res=(res*b)%mod;
	return res;
}

void solve() {
	int n; cin >> n;
	vi a(n);
	for(int &x: a) cin >> x;

	vi lf(n, -1), ri(n, n);
	stack<int> ms;
	for(int i = 0; i<n; i++) {
		while(ms.size() && a[ms.top()] < a[i]) ms.pop();
		if(ms.size()) lf[i] = ms.top();
		ms.push(i);
	}
	ms = stack<int>();
	for(int i = n-1; i>=0; i--) {
		while(ms.size() && a[ms.top()] < a[i]) ms.pop();
		if(ms.size()) ri[i] = ms.top();
		ms.push(i);
	}

	vvi dp(n, vi(2, -1));
	auto go = [&](int idx, int right, auto&& go) -> int {
		if(idx == -1 || idx == n) return 0;

		auto &ref = dp[idx][right];
		if(ref != -1) return ref;

		ref = 0;
		ll tp;
		if(!right) {
			tp = ((idx - lf[idx]) * modpow(idx + 1, mod-2)) % mod;
			ll ntp = (1 + mod - tp) % mod;
			ref = (ref + (ntp * go(lf[idx], right, go)) % mod) % mod;
		} else {
			tp = ((ri[idx] - idx) * modpow(n - idx, mod-2)) % mod;
			ll ntp = (1 + mod - tp) % mod;
			ref = (ref + (ntp * go(ri[idx], right, go)) % mod) % mod;
		}

		if(lf[idx] == -1 && ri[idx] == n) return ref;

		ll tot = (n - ri[idx]) + lf[idx] + 1;
		ll riprob = ((n - ri[idx]) * modpow(tot, mod-2)) % mod;
		ll lfprob = ((lf[idx] + 1) * modpow(tot, mod-2)) % mod;
		ref = (ref + (tp * (riprob * (1 + go(ri[idx], 1, go)) % mod) % mod) % mod) % mod;
		ref = (ref + (tp * (lfprob * (1 + go(lf[idx], 0, go)) % mod) % mod) % mod) % mod;

		return ref;
	};

	int mx = max_element(all(a)) - a.begin();
	for(int i = 0; i<n; i++) {
		if(mx == i) {
			cout << "0 ";
			continue;
		}
		ll moves = 0;
		ll tot = (n - ri[i]) + lf[i] + 1;
		ll riprob = ((n - ri[i]) * modpow(tot, mod-2)) % mod;
		ll lfprob = ((lf[i] + 1) * modpow(tot, mod-2)) % mod;
		moves = (moves + (riprob * go(ri[i], 1, go)) % mod) % mod;
		moves = (moves + (lfprob * go(lf[i], 0, go)) % mod) % mod;
		ll C = i < mx ? n - mx : mx + 1;
		ll ans = (((n - moves + mod) % mod) * modpow(C, mod-2)) % mod;
		cout << ans << " ";
	}
	cout << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

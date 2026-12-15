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

ll modpow(ll b, ll e) {
	ll res = 1;
	for(; e; b=b*b, e/=2)
		if(e & 1) res*=b;
	return res;
}

void solve() {
	int a, b; cin >> a >> b;
	if(a == b) return void(cout << "-1\n");

	map<int, int> fcta, fctb;
	for(int i = 2; i*i<=a; i++) {
		while(a % i == 0) fcta[i]++, a/=i;
	}
	if(a > 1) fcta[a]++;
	for(int i = 2; i*i<=b; i++) {
		while(b % i == 0) fctb[i]++, b/=i;
	}
	if(b > 1) fctb[b]++;
	
	ll res = 2e9;
	for(auto [p, cnt]: fcta) {
		int cnt2 = fctb.count(p) ? fctb[p] : 0;
		if(cnt == cnt2) continue;
		res = min(res, modpow(p, min(cnt, cnt2) + 1));
	}
	for(auto [p, cnt]: fctb) {
		int cnt2 = fcta.count(p) ? fcta[p] : 0;
		if(cnt == cnt2) continue;
		res = min(res, modpow(p, min(cnt, cnt2) + 1));
	}
	cout << res << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

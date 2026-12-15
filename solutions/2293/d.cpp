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

vector<ll> facts(1e6, 1);
ll choose(ll n, ll k) {
	if(n < k) return 0;
	return (facts[n] * modpow((facts[k] * facts[n-k])%mod, mod-2)) % mod;
}

void solve() {
	int n; cin >> n;
	map<int, int> freq;
	for(int i = 0; i<n; i++) {
		int x; cin >> x;
		freq[x]++;
	}
	ll res = 0;
	for(auto [el, cnt]: freq) {
		for(int i = 0; i<cnt; i++) {
			res = (res + facts[n-1]) % mod;
			ll th = (choose(n-2, cnt-1) * facts[cnt-1]) % mod;
			th = ((n-1) * th) % mod;
			th = (facts[n-cnt] * th) % mod;
			res = (res + th) % mod;
		}
	}
	cout << res << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	for(int i = 1; i<1e6; i++) facts[i] = (facts[i-1] * i) % mod;
	int t; cin >> t;
	while(t--) solve();
}

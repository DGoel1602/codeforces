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

vector<ll> facts(1e6, 1);
const ll mod = 1e9+7;

ll modpow(ll b, ll e) {
	ll res = 1;
	for(; e; b=(b*b)%mod, e/=2)
		if( e &1) res=(res*b)%mod;
	return res;
}

ll choose(ll n, ll k) {
	if(k > n) return 0;
	return (facts[n] * modpow((facts[k]*facts[n-k])%mod, mod-2)) % mod;
}

void solve() {
	int n; cin >> n;
	vi a(n);
	for(int &x: a) cin >> x;

	vi cur(29, 0);
	for(int i = n; i>=1; i--) {
		int sum = a[i-1];
		int expsum = 0;
		for(int j = 0; j<29; j++) {
			int cnt = choose(cur[j], i);
			expsum = (expsum + (cnt * (1 << j)) % mod) % mod;
		}
		int diff = (sum + mod - expsum) % mod;
		for(int j = 0; j<29; j++) if(diff & (1 << j)) cur[j] += i;
	}

	vi res(n);
	for(int i = 0; i<29; i++) {
		for(int j = 0; j<cur[i]; j++) res[j] |= (1 << i);
	}
	for(int x: res) cout << x << " ";
	cout << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	for(int i = 1; i<1e6; i++) facts[i] = (facts[i-1] * i) % mod;
	int t; cin >> t;
	while(t--) solve();
}

#include <bits/stdc++.h>
#include <numeric>
using namespace std;

using ll = long long;
#define int ll

using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int, int>;
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i < b; ++i)

const ll mod = 1e9 + 7;

vector<vector<ll>> tri(2005, vector<ll>(2005));

ll modpow(ll b, ll e) {
	ll res = 1;
	for(; e; b=(b*b)%mod, e/=2)
		if(e & 1) res=(res*b)%mod;
	return res;
}

void solve() {
	int n, q; cin >> n >> q;
	vi a(n);
	for(int &x: a) cin >> x;

	while(q--) {
		int k, x; cin >> k >> x;
		--x; --k;
		ll res = 1;
		for(int i = 0; i<=x; i++) {
			ll row = k+x-i;
			ll col = k;
			ll th = tri[row][col];
			res = (res * modpow(a[i], th)) % mod;
		}
		cout << res << '\n';
	}
}

// xxxx
// xxxx
// 
// xxxxx
//  xxxx 
//   xxx 
//    xx 
//     x
// 4 1 
// 3 1 

// xxxxx
//  xxxx
//   xxx
//   	xx
//   	 x
// 4 2 
// 3 2
// 2 2
//
// 111
// 321
// 631
//
// 1 
// 1 1 
// 1 2 1 
// 1 3 3 1 
// 1 4 6 4 1

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	tri[0][0] = 1;
	for(int i = 1; i<2005; i++) {
		tri[i][0] = tri[i][i] = 1;
		for(int j = 1; j<i; j++) {
			tri[i][j] = (tri[i-1][j-1] + tri[i-1][j]) % (mod-1);
		}
	}
	int t; cin >> t;
	while(t--) solve();
}

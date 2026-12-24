#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define int ll

using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int, int>;
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i < b; ++i)

const ll mod = 1e9 + 7;

struct DSU {
	int n;
	vi p, sz;
	DSU(int n): n(n), sz(n, 1), p(n) {
		iota(p.begin(), p.end(), 0);
	}
	int find(int x) {
		if(x != p[x]) return p[x] = find(p[x]);
		return x;
	}
	int join(int a, int b) {
		a = find(a), b = find(b);
		if(a == b) return false;
		if(sz[a] < sz[b]) swap(a, b);
		sz[a] += sz[b];
		n--;
		p[b] = a;
		return true;
	}
};

ll modpow(ll b, ll e) {
	ll res = 1;
	for(; e; b=(b*b)%mod, e/=2)
		if(e & 1) res=(res*b)%mod;
	return res;
}

void solve() {
	int n, m; cin >> n >> m;
	vvi dp(n, vi(2, -1));
	auto go = [&](int i, int sm, auto&& go) -> int {
		if(i == 0) return sm;
		auto &ref = dp[i][sm];
		if(ref != -1) return ref;
		ref = 0;
		if(!sm) {
			ref = ((m-2) * go(i-1, 0, go)) % mod;
			ref = (ref + go(i-1, 1, go)) % mod;
		} else {
			ref = ((m-1) * go(i-1, 0, go)) % mod;
		}
		return ref;
	};
	//cout << (go(n-1, 0, go) * m * (m-1) << '\n';
	
	DSU dsu(n);
	vi a(n);
	for(int &x: a) cin >> x, --x;
	rep(i, 0, n) {
		if(a[i] == i) return void(cout << "0\n");
		dsu.join(i, a[i]);
	}

	vi vis(n, 0);
	ll res = 1;
	for(int i = 0; i<n; i++) if(!vis[i]) {
		map<int, int> idx;
		int cur = i;
		while(!vis[cur]) {
			idx[cur] = idx.size();
			vis[cur] = 1;
			cur = a[cur];
		}
		if(!idx.count(cur)) continue;
		int cyc_sz = idx.size() - idx[cur];
		int cyc_val = (((go(cyc_sz-1, 0, go) * m) % mod) * (m-1)) % mod;
		int ot_val = modpow(m-1, dsu.sz[dsu.find(i)] - cyc_sz);
		int val = (cyc_val * ot_val) % mod;
		res = (res * val) % mod;
	}
	cout << res << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t = 1;
	while(t--) solve();
}

// 3*2*2*
//

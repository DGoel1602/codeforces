#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int, int>;
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i < b; ++i)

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

void solve() {
	int n, m; cin >> n >> m;	
	DSU dsu(n);
	vi deg(n);
	for(int i = 0; i<m; i++) {
		int u, v; cin >> u >> v;
		--u; --v;
		deg[u]++; deg[v]++;
		dsu.join(u, v);
	}
	vvi comps(n, vi(3, 0));
	for(int i = 0; i<n; i++) {
		if(deg[i] > 2) return void(cout << "-1\n");
		comps[dsu.find(i)][deg[i]]++;
	}
	for(int i = 0; i<n; i++) {
		int a = comps[i][0], b = comps[i][1], c = comps[i][2];
		if(!a && !b && !c) continue;
		if(a == 1 && !b && !c) continue;
		if(!a && b == 2 && c == dsu.sz[i] - 2) continue;
		cout << "-1\n";
		return;
	}

	int cmp = dsu.n;
	ll res = 1;
	ll mod = 1e9 + 7;
	for(int i = 1; i<=cmp; i++) res = (res * i) % mod;
	for(int i = 0; i<n; i++) if(dsu.find(i) == i && dsu.sz[i] > 1) res = (res * 2) % mod;
	cout << res << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t = 1;
	while(t--) solve();
}

#include <bits/stdc++.h>
using namespace std;

struct DSU {
	vector<int> p, sz;
	DSU(int n): p(n), sz(n, 1) {
		iota(p.begin(), p.end(), 0);
	}
	int find(int x) {
		if(x != p[x]) return p[x] = find(p[x]);
		return x;
	}
	int join(int a, int b) {
		a = find(a), b = find(b);
		if(a == b) return false;
		if(sz[b] > sz[a]) swap(a, b);
		p[b] = a;
		sz[a] += sz[b];
		return true;
	}
};

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, m, q; cin >> n >> m >> q;
	set<pair<int, int>> exist;
	for(int i = 0; i<m; i++) {
		int u, v; cin >> u >> v;
		--u; --v;
		exist.insert({u, v});
	}
	vector<pair<int, int>> queries;
	for(int i = 0; i<q; i++) {
		char c; cin >> c;
		if(c == 'Q') {
			int idx; cin >> idx;
			--idx;
			queries.push_back({-1, idx});
		} else {
			int u, v; cin >> u >> v;
			--u; --v;
			int rem = exist.erase({u, v});
			rem += exist.erase({v, u});
			if (rem) queries.push_back({u, v});
		}
	}
	reverse(queries.begin(), queries.end());

	DSU dsu(n);
	for(auto [u, v]: exist) dsu.join(u, v);

	vector<int> res;
	for(auto [u, v]: queries) {
		if(u == -1) {
			res.push_back(dsu.sz[dsu.find(v)]);
		} else {
			dsu.join(u, v);
		}
	}
	reverse(res.begin(), res.end());
	for(int x: res) cout << x << "\n";
}

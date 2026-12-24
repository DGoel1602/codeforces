#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int, int>;
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i < b; ++i)

void solve() {
	int n; cin >> n;
	vi c(n);
	for(int &x: c) cin >> x;
	vvi adj(n);
	for(int i = 0; i<(n-1); i++) {
		int u, v; cin >> u >> v;
		adj[--u].push_back(--v);
		adj[v].push_back(u);
	}
	int root = max_element(all(c)) - c.begin();
	rep(i, 0, n) if(c[i] == c[root] && adj[i].size() == 1) root = i;

	vi mark(n);
	vector<int> marked;
	marked.push_back(root);
	mark[root] = 1;
	auto dfs = [&](int u, int p, auto&& dfs) -> bool {
		for(int v: adj[u]) if(v != p) {
			int delta = c[v] - c[u];
			if(delta < -1 || delta > 0) return false;
			if(delta == -1) marked.push_back(v), mark[v] = 1;
			if(!dfs(v, u, dfs)) return false;
		}
		return true;
	};
	if(!dfs(root, -1, dfs)) return void(cout << "-1\n");
	if(marked.size() != c[root]) return void(cout << "-1\n");
	rep(i, 0, n) if(adj[i].size() == 1 && i != root && !mark[i]) return void(cout << "-1\n");

	vi depth(n);
	auto dfs2 = [&](int u, int p, int d, auto&&dfs2) -> void {
		depth[u] = d;
		for(int v: adj[u]) if(v != p) dfs2(v, u, d+1, dfs2);
	};
	dfs2(root, -1, 0, dfs2);

	sort(all(marked), [&](int a, int b) -> bool { return depth[a] < depth[b]; });
	int cur = n;
	vi res(n);
	for(int x: marked) res[x] = cur--;

	vi al(n);
	iota(all(al), 0);
	sort(all(al), [&](int a, int b) -> bool { return depth[a] < depth[b]; });
	cur = 1;
	for(int x: al) if(!res[x]) res[x] = cur++;

	auto dfs3 = [&](int u, int p, auto&& dfs3) -> int {
		int th = 0;
		for(int v: adj[u]) if(v != p) {
			th = max(th, dfs3(v, u, dfs3));
			if(th >= res[u] && mark[u]) return 1e8;
		}
		return max(th, res[u]);
	};
	if(dfs3(root, -1, dfs3) > 1e7) return void(cout << "-1\n");

	for(int x: res) cout << x << " ";
	cout << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

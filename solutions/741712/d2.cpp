#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int, int>;
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i < b; ++i)

void encode() {
	int n; cin >> n;
	string s; cin >> s;
	int st = 7;

	vector<pii> edges;
	auto add = [&](int u, int v) -> void {
		edges.push_back({u, v});
	};
	auto ml = [&](int cnt) {
		if(cnt == 1) add(st, st+1), st++;
		else if(cnt == 2) add(st, st+2), add(st+1, st+2), st += 2;
		else add(st, st+3), add(st+1, st+3), add(st+2, st+3), st += 3;
	};
	add(1, 2);
	add(2, 3);
	add(3, 7);
	add(7, 5);
	add(5, 6);
	add(4, 7);

	for(char c: s) {
		c = c - 'a';
		int f = c/9;
		int s = (c%9)/3;
		int l = ((c%9)%3);
		ml(f+1), ml(s+1), ml(l+1);
	}

	add(st, st+1);
	st++;
	cout << st << '\n';
	for(auto [u, v]: edges) cout << u << " " << v << '\n';
}

int fr(vvi &adj, int st) {
	int n = adj.size();
	vi dist(n, -1);
	dist[st] = 0;
	int res = st;
	queue<int> q;
	q.push(st);
	while(q.size()) {
		int u = q.front(); q.pop();
		for(int v: adj[u]) if(dist[v] == -1) {
			dist[v] = dist[u] + 1;
			res = v;
			q.push(v);
		}
	}
	return res;
};

vi szs(vvi &adj, int n, int root) {
	int far = fr(adj, root);
	vi markers(n, -1), depth(n), reached(n);
	queue<pair<int, int>> q;
	int cur = 1;
	auto dfs2 = [&](int u, int p, int d, auto&& dfs2) -> void {
		depth[u] = d;
		for(int v: adj[u]) if(v != p) dfs2(v, u, d+1, dfs2);
	};
	dfs2(root, -1, 0, dfs2);
	auto dfs = [&](int u, int p, auto&& dfs) -> bool {
		bool have = false || u == far;
		for(int v: adj[u]) if(v != p) if(dfs(v, u, dfs)) have = true;
		if(have) {
			markers[u] = depth[u];
			q.push({u, depth[u]});
			reached[u] = 1;
		}
		return have;
	};
	dfs(root, -1, dfs);
	while(q.size()) {
		auto [u, start] = q.front(); q.pop();
		for(int v: adj[u]) if(!reached[v]) {
			reached[v] = 1;
			q.push({v, start});
			markers[v] = start;
		}
	}
	vi res(n);
	for(int x: markers) res[x]++;

	if(res[3] != 4) return {-1, far};
	return res;
};

void decode() {
	int n; cin >> n;
	vvi adj(n);
	for(int i = 0; i<(n-1); i++) {
		int u, v; cin >> u >> v;
		--u; --v;
		adj[u].push_back(v);
		adj[v].push_back(u);
	}
	int root = fr(adj, 0);
	vi ds = szs(adj, n, root);
	if(ds[0] == -1) root = ds[1], ds = szs(adj, n, root);

	for(int i = 4; i<n; i+=3) {
		int f = ds[i], s = ds[i+1], l = ds[i+2];
		if(!f || !s || !l) break;
		--f; --s; --l;
		cout << (char)('a' + (f*9) + (s*3) + l);
	}
	cout << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	string t; cin >> t;
	int test; cin >> test;
	while(test--) {
		if(t == "ENCODE") encode();
		else decode();
	}
}

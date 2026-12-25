#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int, int>;
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i < b; ++i)

void enc() {
	int n; string s; cin >> n >> s;

	int tot = 0;
	int idx = 0;
	for(int i = 0; i<(n-1); i++) {
		tot += s[i]-'0';
		if(s[i] == '0') idx = i+1;
	}
	if(tot == n-1) {
		cout << n << '\n';
		for(int i = 1; i<n; i++) cout << i << " " << i + 1 << '\n';
		cout << "1 3\n";
		return;
	}

	cout << n-1 << '\n';
	for(int i = 2; i<=n; i++) {
		if(s[i-2] == '0') cout << 1 << " " << i << '\n';
		else {
			cout << i << " " << idx + 1 << '\n';
		}
	}
}

void dec() {
	int n, m; cin >> n >> m;
	vector<set<int>> adj(n);
	for(int i = 0; i<m; i++) {
		int u, v; cin >> u >> v;
		--u; --v;
		adj[u].insert(v);
		adj[v].insert(u);
	}
	if(m == n) {
		for(int i = 0; i<(n-1); i++) cout << "1";
		cout << '\n';
		return;
	}
	vi res(n-1);
	auto dfs = [&](int u, int p, int d, auto&& dfs) -> void {
		if(u) res[u-1] = (d%2==0);
		for(int v: adj[u]) if(v != p) dfs(v, u, d+1, dfs);
	};
	dfs(0, -1, 0, dfs);
	for(int x: res) cout << x;
	cout << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	string s; cin >> s;
	int t; cin >> t;
	while(t--) {
		if(s == "first") enc();
		else dec();
	}

}

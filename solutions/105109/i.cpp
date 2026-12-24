#include <algorithm>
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

void solve() {
	int n, m; cin >> n >> m;
	map<int, int> vals;
	for(int i = 0; i<n; i++) {
		string s; cin >> s;
		int x; cin >> x;
		vals[s.size()] = max(vals[s.size()], x);
	}
	vi dp(m+1);
	for(auto &[c, v]: vals) {
		for(int i = c; i<=m; i++) dp[i] = max(dp[i], dp[i-c] + v);
	}
	cout << *max_element(all(dp)) << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t = 1;
	while(t--) solve();
}

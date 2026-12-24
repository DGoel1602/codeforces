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
	vvi a(n, vi(m)), dp(n, vi(m, -1));
	for(auto &vec: a) for(auto &x: vec) cin >> x;

	vvi row_pref(a), col_pref(a);
	for(int i = 0; i<n; i++) for(int j = 1; j<m; j++) row_pref[i][j] += row_pref[i][j-1];
	for(int i = 1; i<n; i++) for(int j = 0; j<m; j++) col_pref[i][j] += col_pref[i-1][j];
	auto go = [&](int i, int j, auto&& go) -> int { 
		if(!i && !j) return 0;
		auto &ref = dp[i][j];
		if(ref != -1) return ref;
		ref = 1e18;
		if(i) ref = min(ref, go(i-1, j, go) + 
				((i >= 2) ? (col_pref[i-2][j] * col_pref[i-2][j]) : 0)
		);
		if(j) ref = min(ref, go(i, j-1, go) + 
				((j >= 2) ? (row_pref[i][j-2] * row_pref[i][j-2]) : 0)
		);
		return ref;
	};
	cout << go(n-1, m-1, go) << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t = 1;
	while(t--) solve();
}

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
	int n; cin >> n;
	vi a(n);
	for(int &x: a) cin >> x;

	vvi dp(n, vi(2, -1));
	auto go = [&](int i, int swp, auto&& go) -> int {
		if(i >= n) return 0;
		auto &ref = dp[i][swp];
		if(ref != -1) return ref;
		
		ref = 1e18;
		int last = !i ? a[0] : (swp ? a[i-2] : a[i-1]);
		ref = min(ref, go(i+1, 0, go) + abs(a[i] - last));
		if(i < (n-1)) ref = min(ref, go(i+2, 1, go) + abs(a[i+1] - (!i ? a[i+1] : last)) + abs(a[i+1] - a[i]));

		return ref;
	};
	cout << go(0, 0, go) << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

#include <bits/stdc++.h>
using namespace std;
#define int long long
signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector<pair<int, int>> a(n);
	for(auto &[b, c]: a) cin >> b >> c;

	vector<vector<double>> dp(1 << n, vector<double>(n, 1e18));
	for(int i = 0; i<n; i++) dp[(1 << n) - 1][i] = 0;

	auto dist = [&](int i, int j) -> double {
		double xx = a[i].first - a[j].first;
		double yy = a[i].second - a[j].second;
		return sqrt(xx*xx + yy*yy);
	};

	for(int mask = (1 << n)-1; mask>=1; mask--) {
		for(int last = 0; last<n; last++) if(mask & (1 << last)) {
			for(int next = 0; next<n; next++) if(!(mask & (1 << next))) {
				int half = next < (n+1)/2;
				if(__builtin_popcount(mask) % 2 && half) continue;
				if(__builtin_popcount(mask) % 2 == 0 && !half) continue;
				dp[mask][last] = min(dp[mask][last],
						dist(last, next) + dp[mask | (1 << next)][next]);
			}
		}
	}

	double best = 1e18;
	for(int i = 0; i<(n+1)/2; i++) {
		best = min(best, sqrt(a[i].first*a[i].first + a[i].second*a[i].second) + dp[1 << i][i]);
	}
	cout << fixed << setprecision(10) << best << '\n';
}

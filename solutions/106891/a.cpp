#include <bits/stdc++.h>
using namespace std;

#define int long long

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector<int> a(n);
	for(int &x: a) cin >> x;
	vector<int> dp(n, -1e18);
	dp[n-1] = 0;
	for(int i = n-2; i>=0; i--) {
		for(int to = i+1; to<n; to++) {
			int idx1 = i+1, idx2 = to+1;
			int mid = (idx1+idx2)/2;
			--mid;
			dp[i] = max(dp[i], a[mid] + dp[to]);
		}
	}
	cout << dp[0] << '\n';
}

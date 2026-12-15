#include <bits/stdc++.h>
#include <numeric>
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
	int TSUM = accumulate(all(a), 0LL);
	int SUM = 0;
	map<int, int> mp;
	int res = 0;
	for(int i = 0; i<(n-1); i++) {
		SUM += a[i];
		int y = TSUM - SUM;
		if(y == -1) {
			if(SUM == 0) res += i;
		} else if(SUM % (y+1) == 0) res += mp[SUM/(y+1)];
		mp[SUM]++;
	}
	cout << res << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

// y, find x such that y * x = SUM - x
// (y+1)*x = SUM
// SUM/(y+1)

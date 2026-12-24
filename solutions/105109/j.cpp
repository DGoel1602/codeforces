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
	set<int> seen;
	int best =0 ;
	for(int i = 0; i<n; i++) {
		int m; cin >> m;
		int th = 0;
		for(int j = 0; j<m; j++) {
			int x; cin >> x;
			th += !seen.count(x);
			seen.insert(x);
		}
		best = max(best, th);
	}
	cout << best << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t = 1;
	while(t--) solve();
}

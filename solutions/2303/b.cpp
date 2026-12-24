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
	int n, k; cin >> n >> k;
	string s; cin >> s;
	vector<bool> seen(n+1, 0);
	for(int i = n-1; i>=0; i--) {
		seen[i] = seen[i+1] || s[i] == 'l';
	}
	int best = 0, cur = 0;
	for(int i = 0; i<(n-1); i++) {
		int cost = (s[i] != 'w') + (!seen[i+1]);
		int left = k - cost;
		if(left < 0) {
			cur += s[i] == 'o';
			continue;
		}
		int res = cur + min(left, i - cur) + 2;
		if(res < 3) {
			cur += s[i] == 'o';
			continue;
		}
		best = max(best, res);
		cur += s[i] == 'o';
	}
	cout << best << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

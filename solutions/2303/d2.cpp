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

const ll inf = 1e18;

void solve() {
	int n, k; cin >> n >> k;
	vi a(n);
	for(int i = 0; i<n; i++) {
		int x, h; cin >> x >> h;
		a[i] = x + h;
	}
	vi a2;
	rep(i, 0, n) {
		if(a[i] > a[0] && a[i] < a.back()) a2.push_back(a[i]);
	}

	vi cp(a2);
	sort(all(cp));
	cp.erase(unique(all(cp)), cp.end());
	for(int &x: a2) x = lower_bound(all(cp), x) - cp.begin();
	int m = a.back() - a[0];
	if(m < 2) return void(cout << max(m, 0LL) << '\n');
	if(m > n+2) return void(cout << "-1\n");

	m--;
	swap(a, a2);
	n = a.size();

	vi dp(n, inf), dp2(m, inf);
	rep(i, 0, n) if(a[i] == 0) {
		dp[i] = 0;
		break;
	}
	dp2[0] = 0;

	vi lasts(m, -1);
	for(int i = 0; i<n; i++) {
		if(lasts[a[i]] != -1) dp[i] = dp[lasts[a[i]]] + 1;
		if(a[i] && lasts[a[i]-1] != -1 && lasts[a[i]-1] > lasts[a[i]])
			dp[i] = min(dp[i], dp2[a[i]-1]);
		dp2[a[i]] = min(dp2[a[i]], dp[i]);
		if(a[i]) dp2[a[i]-1] = inf;
		lasts[a[i]] = i;
	}

	vi cnt(m);
	rep(i, 0, n) cnt[a[i]]++;
	rep(i, 0, m) if(cnt[i] <= k) return void(cout << "-1\n");

	vi ncnt(m);
	rep(i, 0, n) {
		ncnt[a[i]]++;
		if(a[i] == m - 1) continue;
		if(cnt[a[i]+1] - ncnt[a[i]+1] <= k - dp[i]) return void(cout << "-1\n");
	}
	cout << ++m << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

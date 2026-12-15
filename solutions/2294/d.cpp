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
	vi a(n);
	for(int &x: a) cin >> x;
	int OR = 0;
	for(int x: a) OR |= x;
	vi force(7), cnt(7);
	for(int x: a) {
		for(int i = 0; i<7; i++) if(x & (1 << i)) force[i] |= x, cnt[i]++;
	}

	if(!OR) return void(cout << "0\n");

	vector<int> dp(1 << 7, 1e9);
	dp[0] = 0;
	for(int m = 1; m<(1 << 7); m++) {
		for(int x: a) dp[m] = min(dp[m], 1+dp[m&(~x)]);
	}
	int best = 1e9;
	for(int fix = 0; fix<7; fix++) if(cnt[fix]) {
		int need = 0;
		for(int i = fix; i<7; i++) if(!(force[fix] & (1 << i)) && (OR & (1 << i))) need |= (1 << i);
		best = min(best, cnt[fix] + dp[need]);
	}
	cout << n - best << '\n';
}

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

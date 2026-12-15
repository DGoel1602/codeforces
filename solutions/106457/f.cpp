#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
using vi = vector<int>;

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, q; cin >> n >> q;
	vector<pair<int, int>> qs;
	for(int i = 0; i<q; i++) {
		int l, r; cin >> l >> r;
		--l;
		--r;
		qs.push_back({l, r});
	}
	sort(all(qs));

	vector<vector<int>> cnts(n, vector<int>(n));
	vector<int> ec(n);
	for(int i = 0; i<qs.size(); i++) ec[qs[i].second]++;

	int cidx = qs.size()-1;
	for(int i = n-1; i>=0; i--) {
		while(cidx >= 0 && qs[cidx].first > i) {
			ec[qs[cidx].second]--;
			cidx--;
		}

		int cnt = 0;
		for(int j = i; j<n; j++) cnt += ec[j];

		for(int j = i; j<n; j++) {
			cnts[i][j] = cnt;
			cnt -= ec[j];
		}
	}

	vector<vector<int>> dp(n, vector<int>(n, -1));
	auto go = [&](int st, int en, auto&& go) -> int {
		if(st == 0 && en == n - 1) return cnts[0][n-1];
		auto &ref = dp[st][en];
		if(ref != -1) return ref;

		ref = 0;
		if(st) ref = max(ref, go(st-1, en, go) + cnts[st][en]);
		if(en < (n-1)) ref = max(ref, go(st, en+1, go) + cnts[st][en]);

		return ref;
	};

	int best = 0;
	for(int i = 0; i<n; i++) {
		best = max(best, go(i, i, go));
	}
	cout << best << '\n';
}

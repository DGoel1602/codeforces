#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define int ll
#define all(x) (x).begin(), (x).end()
using vi = vector<int>;

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, q; cin >> n >> q;
	vi adds, ends;
	for(int i = 0; i<n; i++) {
		int l, r; cin >> l >> r;
		adds.push_back(l);
		ends.push_back(r);
	}
	sort(all(adds)); sort(all(ends));

	vi pref_a(n+1), pref_e(n+1);
	for(int i = 1; i<=n; i++) pref_a[i] = pref_a[i-1] + adds[i-1];
	for(int i = 1; i<=n; i++) pref_e[i] = pref_e[i-1] + ends[i-1];

	while(q--) {
		int x; cin >> x;

		int lo = 1, hi = 1e9+5;
		while(lo != hi) {
			int m = lo + (hi - lo) / 2;
			int idx1 = upper_bound(all(adds), m) - adds.begin();
			int idx2 = upper_bound(all(ends), m) - ends.begin();
			int sum1 = m * (idx1) - pref_a[idx1] + idx1;
			int sum2 = m * (idx2) - pref_e[idx2];
			int tot = sum1 - sum2;
			if(tot < x) lo = m + 1;
			else hi = m;
		}
		cout << lo << '\n';

	}
}

// 24 - 18 = 6
// 10 - 1 - (10 - 3) = 9 - 7 = 2

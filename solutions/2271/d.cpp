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

void solve() {
	int n, m, k; cin >> n >> m >> k;
	using A = array<int, 2>;
	vector<A> a(n);
	vi ens;
	for(auto &[st, en]: a) cin >> st >> en, ens.push_back(en);

	if(k == 0) return void(cout << (int)1e17 << '\n');

	vi pref = {0};
	rep(i, 0, n) pref.push_back(pref.back() + a[i][1] - a[i][0] + 1);

	auto eval = [&](int x) -> int {
		int idx = lower_bound(all(ens), x) - ens.begin();
		int res = pref[idx];
		if(idx < n && a[idx][0] <= x) res += min(x, a[idx][1]) - a[idx][0] + 1;
		return res;
	};
	auto range_eval = [&](int l, int r) -> int {
		return eval(r) - eval(l-1);
	};

	rep(i, 0, n) {
		if(range_eval(a[i][0], a[i][0]+m-1) >= k && range_eval(a[i][1], a[i][1]+m-1) <= k) {
			int lo = a[i][0], hi = a[i][1];
			while(lo != hi) {
				int mid = lo + (hi - lo) / 2;
				if(range_eval(mid, mid+m-1) > k) lo = mid + 1;
				else hi = mid;
			}
			cout << lo << '\n';
			return;
		}
	}

	vector<A> more;
	more.push_back({1, a[0][0]-1});
	rep(i, 0, (n-1)) more.push_back({a[i][1]+1, a[i+1][0]-1});
	for(auto &[p_st, p_en]: more) {
		if(range_eval(p_st, p_st+m-1) <= k && range_eval(p_en, p_en+m-1) >= k) {
			int lo = p_st, hi = p_en;
			while(lo != hi) {
				int mid = lo + (hi - lo) / 2;
				if(range_eval(mid, mid+m-1) < k) lo = mid + 1;
				else hi = mid;
			}
			cout << lo << '\n';
			return;
		}
	}
	cout << "-1\n";
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

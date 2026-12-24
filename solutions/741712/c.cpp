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
	int n, k; cin >> n >> k;
	vi a(n);
	for(int &x: a) cin >> x;
	vi pref = {0};
	for(int x: a) pref.push_back(pref.back() + x);
	int init = accumulate(all(pref), 0LL);

	auto eval = [&](int i, int j) {
		int cnt = j - i;
		int ret = init + cnt * (a[j] - a[i]);
		return ret;
	};

	auto works = [&](int val) -> bool {
		int left = -1;
		int res = 0;
		for(int right = 0; right<n; right++) {
			while(left + 1 < right && eval(left + 1, right) >= val) left++;
			res += left + 1;
		}
		return res >= k;
	};

	int lo = 0, hi = 1e17;
	while(lo != hi) {
		int mid = lo + (hi - lo + 1) / 2;
		if(!works(mid)) hi = mid - 1;
		else lo = mid;
	}
	cout << lo << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

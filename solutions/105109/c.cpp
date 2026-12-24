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
	int n; cin >> n;
	vi a(n);
	for(int &x: a) cin >> x;

	stack<int> ms;
	vi lf(n, -1), ri(n, n);
	for(int i = 0; i<n; i++) {
		while(ms.size() && a[ms.top()] < a[i]) ms.pop();
		if(ms.size()) lf[i] = ms.top();
		ms.push(i);
	}
	ms = stack<int>();
	for(int i = n-1; i>=0; i--) {
		while(ms.size() && a[ms.top()] <= a[i]) ms.pop();
		if(ms.size()) ri[i] = ms.top();
		ms.push(i);
	}

	vi pref = {0};
	for(int x: a) pref.push_back(pref.back() + x);

	int res = 0;
	for(int i = 0; i<n; i++) {
		pair<int, int> left = {lf[i]+1, i}, right = {i, ri[i]-1};
		if(left.second - left.first < right.second - right.first) {
			int cur = 0;
			for(int j = left.second; j>=left.first; j--) {
				cur += a[j];
				int lo = i, hi = ri[i];
				while(lo != hi) {
					int m = lo + (hi - lo) / 2;
					if(pref[m+1] - pref[i+1] + cur < 2 * a[i]) lo = m + 1;
					else hi = m;
				}
				res += lo - i;
			}
		} else {
			int cur = 0;
			for(int j = right.first; j<=right.second; j++) {
				cur += a[j];
				int lo = lf[i], hi = i;
				while(lo != hi) {
					int m = lo + (hi - lo + 1) / 2;
					if(pref[i-1+1] - pref[m] + cur < 2 * a[i]) hi = m - 1;
					else lo = m;
				}
				res += i - lo;
			}
		}
	}

	cout << res << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

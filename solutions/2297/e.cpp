#include <algorithm>
#include <bits/stdc++.h>
#include <numeric>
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
	vector<vector<int>> a(n, vector<int>(n));
	for(auto &vec: a) for(auto &x: vec) cin >> x;

	vector<int> size(n);
	for(int i = 0; i<n; i++) size[i] = *max_element(all(a[i]));
	vector<vector<int>> res(n);
	for(int i = 0; i<n; i++) res[i] = vector<int>(size[i], 1);
	int k = 1;
	for(int i = 1; i<n; i++) {
		int mj = 0;
		for(int j = 0; j<i; j++) if(a[i][j] > a[i][mj]) mj = j;
		int lcp = a[i][mj];
		for(int j = 0; j<lcp; j++) res[i][j] = res[mj][j];
		for(int j = 0; j<i; j++) {
			if(j != mj && a[i][j] != min(lcp, a[mj][j])) {
				cout << "NO\n";
				return;
			}
			if(lcp < size[i] && lcp < size[j] && a[i][j] == lcp)
				res[i][lcp] = max(res[i][lcp], res[j][lcp] + 1);
		}
		if(lcp < size[i]) k = max(k, res[i][lcp]);
	}

	cout << "YES\n";
	cout << k << "\n";
	for(int i = 0; i<n; i++) {
		cout << size[i] << " ";
		for(int x: res[i]) cout << x << " ";
		cout << endl;
	}
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

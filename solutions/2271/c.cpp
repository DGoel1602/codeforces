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
	int cnt = 1 << (__lg(n) + 1);
	cout << (cnt - 1) * 2 + 1 << '\n';
	vi cur;
	for(int i = 0; i<=__lg(n); i++) {
		vi nx(cur);
		nx.push_back(1 << i);
		for(int x: cur) nx.push_back(x);
		swap(nx, cur);
	}

	int tot = 0;
	for(int x: cur) cout << x << " ", tot ^= x;
	cout << tot << " ";
	for(int x: cur) cout << x << " ";
	cout << '\n';
}
// 0 1 3 2 0 1 3 2

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

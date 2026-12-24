#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vvi = vector<vi>;

void solve() {
	int n, m, q; cin >> n >> m >> q;
	vvi reach(n, vi(m, 2));
	int cur = n * m;

	auto check = [&](int i, int j) -> bool {
		if(i < 0 || i >= n || j < 0 || j >= m) return true;
		if(i && reach[i-1][j]) return true;
		if(j && reach[i][j-1]) return true;
		return false;
	};
	auto toff = [&](int i, int j) -> void {
		queue<pair<int, int>> q;
		q.push({i, j});
		while(q.size()) {
			auto [i, j] = q.front(); q.pop();
			if(!reach[i][j]) continue;
			reach[i][j] = 0;
			cur--;
			if(!check(i+1, j)) q.push({i+1, j});
			if(!check(i, j+1)) q.push({i, j+1});
		}
	};

	while(q--) {
		int y, x; cin >> y >> x;
		--y; --x;
		toff(y, x);
		cout << cur << '\n';
	}
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

#include <bits/stdc++.h>
#include <queue>
using namespace std;

using ll = long long;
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

	auto works = [&](int B) -> bool {
		priority_queue<int> pq;
		for(int x: a) pq.push(x);
		int cur = k + 2*B + n-1;
		int made = 0;
		while(pq.size()) {
			int x = pq.top(); pq.pop();
			if(cur >= x) {
				cur--;
				if(cur < 0) return false;
			}
			else {
				pq.push((x+1)/2);
				pq.push((x+1)/2);
				made++;
				if(made > B) return false;
			}
		}
		return true;
	};

	int lo = 0, hi = n;
	while(lo != hi) {
		int m = lo + (hi - lo) / 2;
		if(!works(m)) lo = m + 1;
		else hi = m;
	}


	cout << 2*lo + n << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

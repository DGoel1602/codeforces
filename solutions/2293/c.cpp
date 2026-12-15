#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int, int>;
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i < b; ++i)

struct Node {
	int lo, hi, mid;
	Node *left, *right;
	int val = 0;
	Node(int l, int r): lo(l), hi(r), mid((l+r)/2) {
		if(l == r - 1) return;
		left = new Node(lo, mid);
		right = new Node(mid, hi);
	}
	void update(int i, int x) {
		if(lo == hi - 1) return void(val = x);
		if(i < mid) left->update(i, x);
		else right->update(i, x);
		val = left->val + right->val;
	}
	int query(int l, int r) {
		if(l >= hi || r <= lo) return 0;
		if(r >= hi && l <= lo) return val;
		return left->query(l, r) + right->query(l, r);
	}
};

void solve() {
	int n; cin >> n;
	vi a(n);
	for(int &x: a) cin >> x;
	map<int, vector<int>> mp;
	int res = 0;
	Node st(0, n);
	for(int i = 0; i<n; i++) {
		int x = a[i];
		for(int j = sz(mp[x])-1; j>=sz(mp[x])-2; j--) {
			if(j < 0) break;
			int idx = mp[x][j];
			res += st.query(idx+1, i) == i - idx - 1;
		}
		if(sz(mp[x])) st.update(mp[x].back(), 0);
		st.update(i, 1);
		mp[x].push_back(i);
	}
	cout << res << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

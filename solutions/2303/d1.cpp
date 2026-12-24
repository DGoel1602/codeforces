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

const ll inf = 1e18;

struct Node {
	int lo, hi, mid;
	int val = inf;
	Node *left, *right;
	Node(int l, int r): lo(l), hi(r), mid((l+r)/2) {
		if(l == r - 1) return;
		left = new Node(lo, mid);
		right = new Node(mid, hi);
	}
	void update(int i, int x) {
		if(lo == hi - 1) return void(val = min(val, x));
		if(i < mid) left->update(i, x);
		else right->update(i, x);
		val = min(left->val, right->val);
	}
	int query(int l, int r) {
		if(l >= hi || r <= lo) return inf;
		if(r >= hi && l <= lo) return val;
		return min(left->query(l, r), right->query(l, r));
	}
};

void solve() {
	int n; cin >> n;
	vi hs(n), xs(n);
	vi comb;
	for(int i = 0; i<n; i++) {
		cin >> xs[i] >> hs[i];
		comb.push_back(xs[i] + hs[i]);
		comb.push_back(comb.back() + 1);
	}
	vi cp(comb);
	sort(all(cp));
	cp.erase(unique(all(cp)), cp.end());

	auto conv = [&](int x) -> int {
		return lower_bound(all(cp), x) - cp.begin();
	};

	Node st(0, cp.size());
	st.update(conv(xs.back() + hs.back()), 0);
	for(int i = n-2; i>=0; i--) {
		int dpval = st.query(0, conv(xs[i]+hs[i])+1);
		dpval = min(dpval, 1 + st.query(0, conv(xs[i]+hs[i]+1)+1));
		st.update(conv(xs[i]+hs[i]), dpval);
		if(i == 0) {
			if(dpval > 1e10) return void(cout << "-1\n");
			else cout << dpval << '\n';
		}
	}
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

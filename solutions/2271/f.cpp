#include <algorithm>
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
	vector<int> vals;
	Node(int l, int r): lo(l), hi(r), mid((l+r)/2) {
		if(l == r - 1) return;
		left = new Node(lo, mid);
		right = new Node(mid, hi);
	}
	void update(int i, int x) {
		if(lo == hi - 1) return void(vals.push_back(x));
		if(i < mid) left->update(i, x);
		else right->update(i, x);
		vals.push_back(x);
	}
	int query(int l, int r, int x) {
		if(l >= hi || r <= lo) return 2e9;
		if(r >= hi && l <= lo) {
			int idx = lower_bound(all(vals), x) - vals.begin();
			if(idx == vals.size()) return 2e9;
			return vals[idx];
		};
		return min(left->query(l, r, x), right->query(l, r, x));
	}
};

void solve() {
	int n; cin >> n;
	vi a(n);
	for(int &x: a) cin >> x;
	vi cp(a);
	sort(all(cp));
	cp.erase(unique(all(cp)), cp.end());
	for(int &x: a) x = lower_bound(all(cp), x) - cp.begin();

	Node st(0, n+5);
	for(int i = 0; i<n; i++) st.update(a[i], i);
	vi ri(n, n);
	for(int i = 0; i<n; i++) ri[i] = st.query(a[i], n+5, i+1);

	stack<int> ms;
	vi lf(n, -1);
	for(int i =0 ; i<n; i++) {
		while(ms.size() && a[ms.top()] < a[i]) ms.pop();
		if(ms.size()) lf[i] = ms.top();
		ms.push(i);
	}

	vi bdp(n+1);
	bdp[n] = 1;
	for(int i = n-1; i>=0; i--) {
		bdp[i] = ri[i] < n && a[ri[i]] == a[i] && (bdp[ri[i]] || bdp[ri[i]+1]);
	}
	if(bdp[0]) return void(cout << "0\n");
	if(*max_element(all(a)) == a[0]) return void(cout << "1\n" << n << " " << cp[a[0]] << '\n');
	if(*max_element(all(a)) == a.back()) return void(cout << "1\n" << 1 << " " << cp[a.back()] << '\n');

	vvi dp(n, vi(2, -1));
	auto go = [&](int i, int lf, auto&& go) -> int {
		if(i >= n) return 1;
		if(i == n - 1) return 0;
		auto &ref = dp[i][lf];
		if(ref != -1) return ref;
		
		ref = ri[i] < n && a[ri[i]] == a[i] && (go(ri[i], lf, go) || go(ri[i]+1, lf, go));
		if(lf) {
			int ai = ri[i];
			int ari = st.query(a[i], n+5, ai+1);
			if(ari < n && a[ari] == a[i]) ref |= go(ari, 0, go) || go(ari+1, 0, go);
		}
		if(lf) {
			int ai = st.query(cp.size()-1, cp.size(), i+1);
			if(ai < n) ref |= go(ai, 0, go) || go(ai+1, 0, go);
		}
		return ref;
	};
	if(go(0, 1, go)) {
		cout << "1\n";
		int i = 0;
		while (i < n - 1) {
			int ai = ri[i];
			int ari = st.query(a[i], n+5, ai+1);
			if(ari < n && a[ari] == a[i]) {
				int res = go(ari, 0, go) || go(ari+1, 0, go);
				if(res) {
					cout << ri[i] + 1 << " " << cp[a[i]] << '\n';
					return;
				}
			}
		 	ai = st.query(cp.size()-1, cp.size(), i+1);
			if(ai < n) if(go(ai, 0, go) || go(ai+1, 0, go)) {
				cout << i + 1 << " " << cp.back() << '\n';
				return;
			};

			if(go(ri[i], 1, go)) i = ri[i];
			else i = ri[i] + 1;
		}
	}

	vi bbdp(n);
	rep(i, 1, n) {
		bbdp[i] = lf[i] >= 0 && a[lf[i]] == a[i] && (bbdp[lf[i]] || lf[i] - 1 < 0 || bbdp[lf[i]-1]);
	}

	int ls = -1;
	for(int i = 1; i<n; i++) {
		if(a[i] == cp.size()-1) {
			ls = i;
			continue;
		}
		if(ls != -1) {
			if(bdp[i+1] && (bbdp[ls] || ls == 0 || bbdp[ls-1])) {
				cout << "1\n";
				cout << i + 1 << " " << cp.back() << '\n';
				return;
			}
		}
	}

	cout << 2 << '\n';
	cout << 1 << " " << (int)1e9 << '\n';
	cout << n << " " << (int)1e9 << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

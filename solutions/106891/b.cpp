#include <bits/stdc++.h>
using namespace std;

using pii = pair<int, int>;
#define rep(i, a, b) for(int i = a; i<b; ++i)
#define sz(x) (int)(x).size()

template<class T>
struct RMQ {
	vector<vector<T>> jmp;
	RMQ(const vector<T>& V) : jmp(1, V) {
		for (int pw = 1, k = 1; pw * 2 <= sz(V); pw *= 2, ++k) {
			jmp.emplace_back(sz(V) - pw * 2 + 1);
			rep(j,0,sz(jmp[k]))
				jmp[k][j] = min(jmp[k - 1][j], jmp[k - 1][j + pw]);
		}
	}
	T query(int a, int b) {
		int dep = 31 - __builtin_clz(b - a);
		return min(jmp[dep][a], jmp[dep][b - (1 << dep)]);
	}
};
template<class T>
struct RMQ2 {
	vector<vector<T>> jmp;
	RMQ2(const vector<T>& V) : jmp(1, V) {
		for (int pw = 1, k = 1; pw * 2 <= sz(V); pw *= 2, ++k) {
			jmp.emplace_back(sz(V) - pw * 2 + 1);
			rep(j,0,sz(jmp[k]))
				jmp[k][j] = max(jmp[k - 1][j], jmp[k - 1][j + pw]);
		}
	}
	T query(int a, int b) {
		int dep = 31 - __builtin_clz(b - a);
		return max(jmp[dep][a], jmp[dep][b - (1 << dep)]);
	}
};

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, q; cin >> n >> q;
	vector<int> a(n);
	for(int i = 0; i<n; i++) {
		int x; cin >> x;
		a[i] = x;
	}
	RMQ mn(a);
	RMQ2 mx(a);
	while(q--) {
		int l, r; cin >> l >> r;
		--l;
		pii res = {mx.query(l, r), mn.query(l, r)};
		cout << res.second << " " << res.first << '\n';
	}

}

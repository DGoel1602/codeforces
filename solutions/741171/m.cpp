#include <bits/stdc++.h>
#include <cmath>
using namespace std;

#define approx(a, b) (b-a) / 6 * (f(a) + 4 * f((a+b) / 2) + f(b))
using ld = long double;
using ll = long long;

const ld eps = 1e-8;

template<class F>
ld adapt(F &f, ld a, ld b, ld A, int iters) {
	ld m = (a+b) / 2;
	ld A1 = approx(a, m), A2 = approx(m, b);
	if(!iters && (abs(A1 + A2 - A) < eps || b-a < eps)) return A;
	ld left = adapt(f, a, m, A1, max(iters-1, 0));
	ld right = adapt(f, m, b, A2, max(iters-1, 0));
	return left+right;
}

template<class F>
ld integrate(F f, ld a, ld b, int iters = 0) {
	return adapt(f, a, b, approx(a, b), iters);
}

void solve() {
	int k;
	ld n;
	cin >> k >> n;
	ld pi = integrate([&](ld x) -> ld {
			return 1/log(x);
			}, 3, n, 5);

	vector<ld> cnt = {pi, (ld)n/2, ((ld)n/2)-pi};
	vector<vector<ld>> dp(k, vector<ld>(4, -1));
	auto go = [&](int i, int cur, auto&& go) -> ld {
		if(i == k) return cur == 2 || cur == 3;
		auto &ref = dp[i][cur];
		if(ref != -1) return ref;

		ref = 0;
		for(int nx = 0; nx<3; nx++) {
			ref += (cnt[nx]/n) * go(i+1, cur^(nx+1), go);
		}
		return ref;
	};
	cout << fixed << setprecision(10) << go(0, 0, go) << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

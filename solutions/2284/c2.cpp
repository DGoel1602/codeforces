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

typedef unsigned long long ull;
ull modmul(ull a, ull b, ull M) {
	ll ret = a * b - M * ull(1.L / M * a * b);
	return ret + M * (ret < 0) - M * (ret >= (ll)M);
}
ull modpow(ull b, ull e, ull mod) {
	ull ans = 1;
	for (; e; b = modmul(b, b, mod), e /= 2)
		if (e & 1) ans = modmul(ans, b, mod);
	return ans;
}
bool isPrime(ull n) {
	if (n < 2 || n % 6 % 4 != 1) return (n | 1) == 3;
	ull A[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022},
	    s = __builtin_ctzll(n-1), d = n >> s;
	for (ull a : A) {   // ^ count trailing zeroes
		ull p = modpow(a%n, d, n), i = s;
		while (p != 1 && p != n - 1 && a % n && i--)
			p = modmul(p, p, n);
		if (p != n-1 && i != s) return 0;
	}
	return 1;
}

void solve() {
	int a, b; cin >> a >> b;
	int x = b;
	while(!isPrime(x)) x--;
	
	vi res;
	auto push = [&](int x) -> void { if(x) res.push_back(x); };
	if(gcd(a, b-a) == 1) {
		push(b-a);
	} else if(x >= a) {
		push(x-a);
		push(b-x);
	} else {
		vi dp(b-a+1, -1);
		auto go = [&](int i, auto&& go) -> int {
			int cur = i+a;
			if(cur == b) return 0;
			auto &ref = dp[i];
			if(ref != -1) return ref;

			ref = 1e18;
			for(int to = cur+1; to<=b; to++) {
				if(gcd(to-cur, cur) > 1) continue;
				ref = min(ref, 1 + go(to-a, go));
			}
			return ref;
		};
		int cnt = go(0, go);
		int cur = a;
		while(cur != b) {
			for(int to = cur+1; to<=b; to++) {
				if(gcd(to-cur, cur) > 1) continue;
				if(go(to-a, go) == go(cur-a, go) - 1) {
					res.push_back(to-cur);
					cur = to;
					break;
				}
			}
		}
	}

	cout << res.size() << '\n';
	for(int x: res) cout << x << " ";
	cout << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

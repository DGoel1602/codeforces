#include <bits/stdc++.h>
using namespace std;

using big = __uint128_t;
#define all(x) (x).begin(), (x).end()
using vi = vector<int>;

using ull = unsigned long long;
ull rot(ull x) {
	return (x << 23) | (x >> 41);
}
ull unrot(ull x) {
	return (x << 41) | (x >> 23);
}
ull xo(ull x) {
	return (x & ((1LL << 32) - 1)) ^ (x >> 32);
}

big mod = ((big)1 << 64);
big modpow(big b, big e) {
	big res = 1;
	for(; e; e /= 2, b=(b*b)%mod)
		if(e & 1) res = (res*b)%mod;
	return res;
}

big M = 0x9E3779B97F4A7C15, C = 0xD1B54A32D192ED03;
big inv;
ull rev(ull inp) {
	big x = unrot(inp);
	x = (x + mod - C) % mod;
	x = (x * inv) % mod;
	return x;
}


signed main() {
	cin.tie(0)->sync_with_stdio(0);
	inv = modpow(M, mod/2 - 1);

	int q; cin >> q;
	while(q--) {
		ull t; cin >> t;
		cout << rev(t) << " " << rev((t ^ 1) | (1LL << 32)) << '\n';
	}
}

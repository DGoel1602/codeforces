#include <algorithm>
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define int ll

using vi = vector<int>;
#define sz(a) (int)(a).size()
#define all(x) (x).begin(), (x).end()

const ll mod = 1e9+7;

ll modpow(ll b, ll e, ll mod) {
	ll res = 1;
	for(; e; b=(b*b)%mod, e/=2)
		if(e & 1) res=(res*b)%mod;
	return res;
}

struct FT {
    vector<ll> s;
    FT(int n) : s(n) {}
    void update(int pos, ll dif) {
        for(; pos < sz(s); pos |= pos+1) s[pos] += dif;
    }
    ll query(int pos) {
        ll res = 0;
        for(; pos > 0; pos &= pos-1) res += s[pos-1];
        return res;
    }
};

vi get_invs(vi &a) {
	FT ft(sz(a));
	vi res(sz(a));
	for(int i = 0; i<sz(a); i++) {
		res[i] = i - ft.query(a[i]);
		ft.update(a[i], 1);
	}
	return res;
}

signed main() {
    cin.tie(0)->sync_with_stdio(0);
		int q, s; cin >> q >> s;
		vi a;
		set<int> seen;
		s = (modpow(s, 42, mod) + 31415926) % mod;
		while(!seen.count(s)) {
			seen.insert(s);
			a.push_back(s);
			s = (modpow(s, 42, mod) + 31415926) % mod;
		}
		vi prep, cyc;
		for(int i = 0; i<sz(a); i++) {
			if(a[i] == s || cyc.size()) cyc.push_back(a[i]);
			else prep.push_back(a[i]);
		}

		vi cp(prep);
		sort(all(cp));
		cp.erase(unique(all(cp)), cp.end());
		for(int &x: prep) x = lower_bound(all(cp), x) - cp.begin();
		vi cp2(cyc);
		sort(all(cp2));
		cp2.erase(unique(all(cp2)), cp2.end());
		for(int &x: cyc) x = lower_bound(all(cp2), x) - cp2.begin();
		vi cp3(a);
		sort(all(cp3));
		cp3.erase(unique(all(cp3)), cp3.end());
		for(int &x: a) x = lower_bound(all(cp3), x) - cp3.begin();

		vi prep_invs = get_invs(prep);
		vi pref = {0};
		for(int x: prep_invs) pref.push_back(pref.back() + x);

		vi cyc_invs = get_invs(cyc);
		FT ft(sz(cp3));
		for(int i = 0; i<sz(prep); i++) ft.update(a[i], 1);
		for(int i = 0; i<sz(cyc); i++) cyc_invs[i] += sz(prep) - ft.query(a[i + sz(prep)] + 1);
		
		const ll mod2 = 998244353;
		vector<pair<int, int>> pref_linear = {{0, 0}};
		for(int i = 0; i<sz(cyc); i++) {
			pair<int, int> nx = pref_linear.back();
			nx.second = (nx.second + cyc_invs[i]) % mod2;
			nx.first = (nx.first + sz(cp2) - cyc[i] - 1) % mod2;
			pref_linear.push_back(nx);
		}

		auto eval = [&](pair<int, int> lin, int x) -> int {
			x %= mod2;
			ll first = (((((lin.first*x)%mod2)*(x-1))%mod2) * modpow(2, mod2-2, mod2)) % mod2;
			ll second = (lin.second*x)%mod2;
			return (first+second)%mod2;
		};

		while(q--) {
			int n; cin >> n;
			if(n <= sz(prep)) {
				cout << pref[n] % mod2 << '\n';
				continue;
			}
			int res = pref.back();
			n -= sz(prep);
			pair<int, int> plin = pref_linear[n % sz(cyc)];
			pair<int, int> slin = pref_linear.back();
			slin.first = (slin.first + mod2 - plin.first) % mod2;
			slin.second = (slin.second + mod2 - plin.second) % mod2;
			res = (res + eval(plin, (n/sz(cyc))+1) + eval(slin, n/sz(cyc))) % mod2;
			cout << res << '\n';
		}
}
// m*x*(x-1)/2 + bx

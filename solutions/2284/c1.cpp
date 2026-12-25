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

vi sieve(1e6, 1), primes = {1};

void solve() {
	int n; cin >> n;
	vi a(n);
	for(int &x: a) cin >> x;

	for(int &x: a) cout <<  *lower_bound(all(primes), x) << ' ';
	cout << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	for(int i = 2; i<1e6; i++) {
		if(!sieve[i]) continue;
		for(int j = i*i; j<1e6; j+=i) sieve[j] = 0;
		primes.push_back(i);
	}
	int t; cin >> t;
	while(t--) solve();
}

#include <bits/stdc++.h>
#include <numeric>
using namespace std;

using ll = long long;
#define int ll
using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int, int>;
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i < b; ++i)

void solve() {
	int n, m; cin >> n >> m;
	int res = 0;
	vi a(n);
	for(int &x: a) cin >> x;
	if(n == 1) return void(cout << a[0] << '\n');
	
	int g = gcd(n-1, m);
	int p = n*(m-1);
	cout << p - ((p - accumulate(all(a), 0LL)) % g) << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

// 0 0 0 0
// first - 2, last
// last - first, last-1
// anything else - first, last, 2 around

// 0 3 3
// 0 3 0 1
//
// 0 0 0
// 0 0 0 0
// 
// 0 1 3 0
// 0 2 2 0
// 0 3 1 0
// 1 0 1 
// 2 0 2
// 3 0 3

// 0 0 1
// 0 1 2
// 0 2 0
// 1 2 1
// 2 2 2
//
// 0 4 0 0 0
// 0 3 4 4 4
// 4 2 3 3 4
// 4 1 2 2 3
// 4 0 1 1 2
//
//
// 4  1  1 0 1  3
// 4  2  1 0 1  2
// 4  3  1 0 1  1
// 0  3  1 0 0  1
// 0  4  1 0 0  0

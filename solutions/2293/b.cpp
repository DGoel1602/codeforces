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

void solve() {
	int n, k; cin >> n >> k;
	if(n + 1 < k) return void(cout << "NO\n");
	cout << "YES\n";
	cout << n + 1 << '\n';
	cout << "1 ";
	int cur = 3;
	for(int i = 0; i<n; i++) cout << cur << " ", cur *= 2;
	cout << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

// 1 11 110 1100 11000
// 10 110 
// 100 1100 
// 1000

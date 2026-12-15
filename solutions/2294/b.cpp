#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int, int>;
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i < b; ++i)

void solve() {
	int n, k; cin >> n >> k;
	int mx = 5 * (k/2) + (k % 2) * 3;
	int mn = 3 * (k/2) + (k % 2) * 1;
	if(n >= mn && n <= mx) cout << "YES\n";
	else cout << "NO\n";
}

int main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

// 1 2 = 3
// 1 3 = 4
// 2 3 = 5
//
//

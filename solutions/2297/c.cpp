#include <bits/stdc++.h>
#include <assert.h>
using namespace std;

using ll = long long;
using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int, int>;
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i < b; ++i)

int xo(int n) {
	if(n == 0) return 0;
	if(n == 1) return 1;
	if(n == 2) return 3;
	if((n+1)%4 == 0) return 0;
	if((n+3)%4 == 0) return 1;
	if((n+0)%4 == 0) return n;
	return n+1;
}

void solve() {
	int n; cin >> n;
	--n;
	if(xo(n) == n+1) cout << "0\n";
	else if(xo(n) == 0) cout << "1\n";
	else cout << "2\n";
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

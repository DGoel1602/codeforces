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
	map<int, int> freq;
	rep(i, 0, n) { int x; cin >> x; freq[x]++; }
	int cur = 0;
	while(true) {
		if(freq[cur] >= 2*k) cur++;
		else if(freq[cur] == 2*k-1) return void(cout << "YES\n");
		else return void(cout << "NO\n");
	}
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

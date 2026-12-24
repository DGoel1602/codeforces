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
	vi a(n), b(n);
	for(int &x: a) cin >> x;
	for(int &x: b) cin >> x;
	for(int i = 0; i<n-k; i++) if(b[i] != -1 && a[i] != b[i]) return void(cout << "NO\n");
	for(int i = k; i<n; i++) if(b[i] != -1 && a[i] != b[i]) return void(cout << "NO\n");

	map<int, int> mp1, mp2;
	for(int i = n-k; i<k; i++) {
		mp1[a[i]]++;
		if(b[i] != -1) mp2[b[i]]++;
	}
	for(auto [x, cnt]: mp1) if(mp2[x] > cnt) return void(cout << "NO\n");
	for(auto [x, cnt]: mp2) if(mp1[x] < cnt) return void(cout << "NO\n");
	cout << "YES\n";
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

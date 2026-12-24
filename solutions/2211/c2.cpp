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

	for(int i = k; i<n; i++) {
		if(a[i] == a[i-k]) {
			if(b[i] == -1) b[i] = b[i-k];
			if(b[i-k] == -1) b[i-k] = b[i];
			if(b[i] == b[i-k]) continue;
			return void(cout << "NO\n");
		} else {
			if((b[i] == -1 || b[i] == a[i]) && (b[i-k] == -1 || b[i-k] == a[i-k])) {
				b[i] = a[i];
				b[i-k] = a[i-k];
				continue;
			}
			return void(cout << "NO\n");
		}
	}
	rep(i, k, n) {
		if(a[i] == a[i-k]) {
			if(b[i] == -1) b[i] = b[i-k];
			if(b[i-k] == -1) b[i-k] = b[i];
			if(b[i] == b[i-k]) continue;
			return void(cout << "NO\n");
		}
	}
	for(int i = n-k-1; i>=0; i--) {
		if(a[i] == a[i+k]) {
			if(b[i] == -1) b[i] = b[i+k];
			if(b[i+k] == -1) b[i+k] = b[i];
			if(b[i] == b[i+k]) continue;
			return void(cout << "NO\n");
		}
	}

	map<int, int> mp1, mp2;
	for(int i = 0; i<k; i++) {
		mp1[a[i]]++;
		if(b[i] != -1) mp2[b[i]]++;
	}
	for(auto [x, cnt]: mp1) if(mp2[x] > cnt) return void(cout << "NO\n");
	for(auto [x, cnt]: mp2) if(mp1[x] < cnt) return void(cout << "NO\n");
	cout << "YES\n";
}


//   3  4  1  2  3
//   4  3  2  1  4
//
//   3  1  2  3
//   -1 2  1  2

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

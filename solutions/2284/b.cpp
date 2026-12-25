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
	vi a(n);
	for(int &x:a) cin >> x;
	sort(all(a));
	vi res;
	for(int i = n-k; i<n; i++) res.push_back(a[i]);
	for(int i = n-k-1; i>=0; i--) res.push_back(a[i]);
	int cnt = 0, sum = 0;
	for(int i = 0; i<n; i++) {
		if(i*res[i] >= sum) cnt++;
		sum += res[i];
	}
	if(cnt != k) cout << "NO\n";
	else {
		cout << "YES\n";
		for(int x: res) cout << x << " ";
		cout << '\n';
	}
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

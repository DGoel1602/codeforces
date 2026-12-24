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
	vector<pair<double, double>> a(10);
	for(auto &[c, d]: a) cin >> c >> d;
	map<double, int> mp1, mp2;
	for(auto &[c, d]: a) mp1[c]++, mp2[d]++;
	for(auto [_, cnt]: mp1) if(cnt > 2) return void(cout << "CASSETTE\n");
	for(auto [_, cnt]: mp2) if(cnt > 2) return void(cout << "CASSETTE\n");
	cout << "VINYL\n";
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t =1;
	while(t--) solve();
}

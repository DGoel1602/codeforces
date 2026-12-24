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
	int x, y; cin >> x >> y;
	int cnt = 0, res=0;
	if(x == y) res = 1;
	else {
		for(int i = 1; i<=abs(x-y); i++) {
			if(abs(x-y)%i==0)res++;
		}
	}
	cout << res << '\n';
	for(int i = 0; i<x; i++) cout << "1 ";
	for(int i = 0; i<y; i++) cout << "-1 ";
	cout << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t; cin >> t;
	while(t--) solve();
}

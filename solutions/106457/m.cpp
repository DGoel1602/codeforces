#include <bits/stdc++.h>
using namespace std;

#define all(x) (x).begin(), (x).end()
using vi = vector<int>;

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int n, T; cin >> n >> T;
	vi a(n); for(int &x: a) cin >> x;
	sort(all(a));
	int res = 0, sum = 0;
	for(; res<n; res++) {
		sum += a[res];
		if(sum > T) return (cout << res << '\n', 0);
	}
	cout << res << '\n';
}

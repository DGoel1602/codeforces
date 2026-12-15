#include <bits/stdc++.h>
using namespace std;

using vi = vector<int>;

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	n = 2*n-2;
	vi a(n);
	for(int &x: a) cin >> x;
	sort((a).begin(), a.end());
	vector<int> res;
	for(int i = 0; i<n; i++) {
		if(i!=n-1 && a[i] == a[i+1]) i++;
		else res.push_back(a[i]);
	}
	cout << res[0] << " " << res[1] << '\n';
}

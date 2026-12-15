#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
using vi = vector<int>;

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	vector<int> freq(1e6+5);
	for(int i = 0; i<n; i++) { int x; cin >> x; freq[x]++; }
	int best = 0, best_th = 0;
	for(int poss = 1; poss<1e6+5; poss++) {
		int th = 0;
		for(int i = poss; i < 1e6+5; i+=poss) th += freq[i];
		if(best < th * poss) best = th*poss, best_th = poss;
	}
	cout << best_th << '\n';
}

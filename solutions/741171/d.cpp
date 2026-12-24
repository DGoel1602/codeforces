#include <bits/stdc++.h>
using namespace std;

#pragma GCC target("popcnt")

using vi = vector<int>;
#define all(x) begin(x), end(x)
#define sz(x) (int)((x).size())

int main() {
    cin.tie(0)->sync_with_stdio(0);

    int n; cin >> n;
    vi f(n);
    for (auto& v : f) cin >> v;

    rotate(begin(f), begin(f)+n-1, end(f));
    f[0] = (f[0] > 0);

    vi q(n-1); iota(all(q), 1);
    vi in_q(n, 1); in_q[0] = 0;
    while (sz(q)) {
        int i = q.back(); q.pop_back(); in_q[i]=0;
        if (f[i] > 2) {
            if (2*i % n) {
                f[2*i % n] += ((f[i] - 1) / 2);
                if (!in_q[2*i % n]) q.push_back(2*i%n), in_q[2*i%n] = 1;
            } else f[0] = 1;
            f[i] = (f[i] - 1) % 2 + 1;
        }
    }

		using B = bitset<100001>;
		B bs;

		bool flag = f[0] > 0;
		bs[0] = 1;
		B al;
		for(int i = 0; i<=n; i++) al[i] = 1;

		for(int i = 0; i<n; i++) {
			for(int k = 0; k<f[i]; k++) {
				bs = bs | (bs << i) | (bs >> (n-i));
				if(bs[n]) flag = true;
				bs &= al;
			}
		}

		vi res;
		if(flag) res.push_back(0);
		for(int i = 1; i<n; i++) if(bs[i]) res.push_back(i%n);
		cout << res.size() << '\n';
		for(int x: res) cout << x << " ";
		cout << '\n';
}

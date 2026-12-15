#include <bits/stdc++.h>
using namespace std;

#define sz(x) (int)((x).size())
using ll = long long;

int main() {
    cin.tie(0)->sync_with_stdio(0);

    ll l1, r1, l2, r2;
    cin >> l1 >> r1 >> l2 >> r2;

    if (l1 > l2) {
        swap(l1, l2);
        swap(r1, r2);
    }

    if (l1) return cout << "NO\n", 0;

    if (l2 <= r1+1) r1 = max(r1, r2);
    else if (r1 == 0 && l2 == r2) return cout << "YES\n1\n" << l2, 0;
    else if (r2-l2 != r1) return cout << "NO\n", 0;

    int mc; ll s = 0;
    for (mc = 0; s < r1; mc++) s = 2*s + 1;

    vector<ll> coins = {1LL};
    s = 1;
    while (sz(coins) < mc) {
        ll lo = coins.back(), hi = s+1;
        while (lo < hi) {
            int md = lo + (hi-lo) / 2;
            ll cur = s + md;
            for (int i = sz(coins)+1; i < mc; i++) {
                cur = 2*cur + 1;
            }
            if (cur >= r1) {
                hi = md;
            } else {
                lo = md+1;
            }
        }
        coins.push_back(lo);
        s += lo;
    }

    cout << "YES\n";
    if (r1 < r2) coins.push_back(l2);
    cout << sz(coins) << '\n';
    for (auto& v : coins) cout << v << ' ';
}

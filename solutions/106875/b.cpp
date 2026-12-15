#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using pii = pair<int, int>;
#define sz(a) (int)(a).size()
#define all(x) begin(x), end(x)

const int B = 250;
const int dim = B;

int main() {
    cin.tie(0)->sync_with_stdio(0);
    int n;
    cin >> n;

    ll ps[dim][dim+1];
    memset(ps, 0, sizeof(ps));

    vi arr(n);
    iota(all(arr), 0);

    auto isect = [&](int l1, int r1, int l2, int r2) -> bool {
        return (l1 < l2 && l2 < r1 && r1 < r2) ||
        (l2 < l1 && l1 < r2 && r2 < r1);
    };

    auto query = [&](int l, int r) -> ll {
        int bl = l / B, br = r / B;
        ll ans = 0;
        if (bl != br) {
            for (int i = 0; i < bl; i++) {
                ans += ps[i][br] - ps[i][bl+1];
            }
            for (int i = bl+1; i < br; i++) {
                ans += ps[i][dim] - ps[i][br+1];
            }
        }
        for (int i = B*bl; i < min(n, B * (bl+1)); i++) {
            if (i > arr[i] && bl == arr[i]/B) continue;
            int a = min(i, arr[i]), b = max(i, arr[i]);
            ans += isect(a, b, l, r);
            // cout << i << ' ' << ans << endl;
        }
        if (br != bl) for (int i = B*br; i < min(n, B * (br+1)); i++) {
            if (i > arr[i] && br == arr[i]/B) continue;
            else if (bl == arr[i] / B) continue;
            int a = min(i, arr[i]), b = max(i, arr[i]);
            ans += isect(a, b, l, r);
        }
        return ans;
    };
    auto upd = [&](int l, int r, int v) -> void {
        int bl = l / B, br = r / B;
        for (int i = br+1; i <= dim; i++) ps[bl][i] += v;
    };

    ll ans = 0;
    for (int i = 0; i < n/2; i++) {
        int a, b;
        cin >> a >> b;
        a--; b--;
        if (a > b) swap(a, b);
        upd(a, b, 1);
        ans += query(a, b);
        swap(arr[a], arr[b]);
    }

    // cout << ans << '\n';

    int q;
    cin >> q;
    while (q--) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        a--; b--; c--; d--;
        int l1 = min(a, b), l2 = min(c, d), r1 = max(a, b), r2 = max(c, d);
        ans -= query(l1, r1);
        // cout << "r1: " << ans << '\n';
        ans -= query(l2, r2);
        upd(l1, r1, -1);
        upd(l2, r2, -1);
        // cout << "r2: " << ans << '\n';
        ans += isect(l1, r1, l2, r2);

        // exit(0);
        swap(arr[a], arr[d]);
        swap(arr[b], arr[c]);
        swap(b, c);

        l1 = min(a, b), l2 = min(c, d), r1 = max(a, b), r2 = max(c, d);
        upd(l1, r1, 1);
        upd(l2, r2, 1);
        ans += query(l1, r1);
        // cout << "q1: " << ans << '\n';
        ans += query(l2, r2);
        // cout << "q2: " << ans << '\n';
        ans -= isect(l1, r1, l2, r2);

        cout << ans << '\n';
    }
}

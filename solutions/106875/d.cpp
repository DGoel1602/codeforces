#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define int ll
#define sz(a) (int)(a).size()
#define all(x) begin(x), end(x)

struct P {
    ll x, y;
    explicit P(ll x=0, ll y=0): x(x), y(y) {}
    P operator-(P o) const { return P(x-o.x, y-o.y); }
    int half() { 
        return y < 0 || (x < 0 && y == 0);
    }
    ll cross(P o) { return x*o.y-y*o.x; }
};
int sideof(P e, P p) { return e.cross(p) > 0; }

signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    vector<P> a(n);
    for(int i = 0; i<n; i++) {
        P p1, p2; cin >> p1.x >> p1.y >> p2.x >> p2.y;
        a[i] = p2 - p1;
    }
    sort(all(a), [&](auto b, auto c) -> bool {
        if(b.half() != c.half()) return b.half() < c.half();
        return b.cross(c) > 0;
    });
    reverse(all(a));

    vector<int> dist(n);
    for(int i = 0; i<n; i++) {
        int lo = 1, hi = n;
        while(lo != hi) {
            int m = lo + (hi - lo + 1) / 2;
            int idx = (i + n - m + 1) % n;
            // cout << i << " " <<  m << " " << idx << endl;
            // cout << a[i].x << " " << a[i].y << " " << a[idx].x << " " << a[idx].y << " " << sideof(a[i], a[idx]) << endl;
            if(sideof(a[i], a[idx])) lo = m;
            else hi = m - 1;
        }
        dist[i] = lo - 1;
    }
    // for(int i = 0; i<n; i++) cout << a[i].x << " "<< a[i].y << " " << dist[i] << "   ";
    // cout << endl;

    vector<int> pref(n+1);
    for(int i = 1; i<=n; i++) pref[i] = pref[i-1] + dist[i-1];

    int best = 1e18;
    for(int fix = 0; fix<n; fix++) {
        int lo = 1, hi = n;
        while(lo != hi) {
            int m = lo + (hi - lo) / 2;
            int idx = (fix + m) % n;
            if(sideof(a[idx], a[fix])) lo = m + 1;
            else hi = m;
        }
        int fidx = (fix + lo + n - 1) % n;

        int th = 0, size = 0;
        if(fidx >= fix) th = pref[fidx+1] - pref[fix], size = fidx - fix + 1;
        else {
            th = pref[fidx + 1] + pref[n] - pref[fix];
            size = fidx + 1 + (n - fix);
        }
        th -= (size*(size-1))/2;
        best = min(best, th);
    }
    cout << best << '\n';
}

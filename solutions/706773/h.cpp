#include <bits/stdc++.h>
using namespace std;
#define sz(a) (int)(a).size()

#define int long long

struct DSU {
    int n;
    vector<int> p, siz, cyc;
    DSU(int n): n(n), siz(n, 1), p(n), cyc(n) {
        iota(p.begin(), p.end(), 0);
    } 
    int find(int x) {
        if(p[x] != x) return p[x] = find(p[x]);
        return p[x];
    }
    bool join(int a, int b) {
        a = find(a), b = find(b);
        if(a == b) {
            if(cyc[a]) return false;
            cyc[a] = 1;
            return true;
        };
        if(siz[b] > siz[a]) swap(a, b);
        if(cyc[a] && cyc[b]) return false;
        p[b] = a;
        siz[a] += siz[b];
        cyc[a] += cyc[b];
        return true;
    }
};


signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    DSU dsu(n);
    int m; cin >> m;
    vector<array<int, 3>> edges(m);
    for(auto &[a, b, c]: edges) cin >> b >> c >> a, --b, --c;
    sort(edges.rbegin(), edges.rend());
    int res = 0;
    for(auto &[c, u, v]: edges) {
        if(!dsu.join(u, v)) res += c;
    }
    cout << res << '\n';
}

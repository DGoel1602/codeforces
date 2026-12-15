#include <bits/stdc++.h>
using namespace std;

#define int long long
using pii = pair<int, int>;

struct DSU {
    int cmp;
    vector<int> p, sz;
    DSU(int n): cmp(n), p(n), sz(n, 1) {
        iota(p.begin(), p.end(), 0);
    } 
    int find(int x) {
        if(x != p[x]) return p[x] = find(p[x]);
        return x;
    }
    int join(int a, int b) {
        a = find(a), b = find(b);
        if(a == b) return false;
        if(sz[b] > sz[a]) swap(a, b);
        p[b] = a;
        cmp--;
        sz[a] += sz[b];
        return true;
    }
};

signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    long long res = 0;
    DSU dsu(n);

    map<int, vector<pii>> xs, ys;
    for(int i = 0; i<n; i++) {
        int x, y; cin >> x >> y;
        xs[x].push_back({y, i});
        ys[y].push_back({x, i});
    }

    vector<array<int, 3>> edges;
    for(auto [x, ps]: xs) {
        if(ps.size() % 2) return(cout << "0\n", 0);
        sort(ps.begin(), ps.end());
        for(int i = 0; i<ps.size(); i++) {
            if(i % 2) {
                res += ps[i].first - ps[i-1].first;
                dsu.join(ps[i].second, ps[i-1].second);
            } else if(i) {
                edges.push_back({2 * (ps[i].first - ps[i-1].first), ps[i].second, ps[i-1].second});
            }
        }
    }
    for(auto [y, ps]: ys) {
        if(ps.size() % 2) return(cout << "0\n", 0);
        sort(ps.begin(), ps.end());
        for(int i = 0; i<ps.size(); i++) {
            if(i % 2) {
                res += ps[i].first - ps[i-1].first;
                dsu.join(ps[i].second, ps[i-1].second);
            } else if(i) {
                edges.push_back({2 * (ps[i].first - ps[i-1].first), ps[i].second, ps[i-1].second});
            }
        }
    }
    
    sort(edges.begin(), edges.end());
    for(auto [c, a, b]: edges) if(dsu.join(a, b)) res += c;
    if(dsu.cmp > 1) return(cout << "0\n", 0);
    cout << res << '\n';
}

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using pii = pair<int, int>;
#define sz(a) (int)(a).size()

vi eulerWalk(vector<vector<pii>> &gr, int nedges, int src=0) {
    int n = sz(gr);
    vi D(n), its(n), eu(nedges), ret, s = {src};
    D[src]++;
    while(!s.empty()) {
        int x = s.back(), y, e, &it = its[x], end = sz(gr[x]);
        if(it == end) { ret.push_back(x); s.pop_back(); continue; }
        tie(y, e) = gr[x][it++];
        if(!eu[e]) {
            D[x]--, D[y]++;
            eu[e] = 1; s.push_back(y);
        }
    }
    for(int x : D) if(x < 0 || sz(ret) != nedges+1) return {};
    return {ret.rbegin(), ret.rend()};
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    
    int n;
    cin >> n;

    map<pii, int> m1, m2;
    vector<vector<pii>> adj1, adj2;
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        x += 100000, y += 100000;
        int d1 = 1, d2;
        if ((x%4) == (y%4)) {
            d2 = 1;
        } else {
            d2 = -1;
        }
        pii c1 = {x+d1, y+d2}, c2 = {x-d1, y-d2};
        if (!m1.count(c1)) {
            adj1.emplace_back();
            m1[c1] = sz(m1);
        }
        if (!m1.count(c2)) {
            adj1.emplace_back();
            m1[c2] = sz(m1);
        }
        adj1[m1[c1]].emplace_back(m1[c2], i);
        adj1[m1[c2]].emplace_back(m1[c1], i);

        c1 = {x+d1, y-d2}, c2 = {x-d1, y+d2};
        if (!m2.count(c1)) {
            adj2.emplace_back();
            m2[c1] = sz(m2);
        }
        if (!m2.count(c2)) {
            adj2.emplace_back();
            m2[c2] = sz(m2);
        }
        adj2[m2[c1]].emplace_back(m2[c2], i);
        adj2[m2[c2]].emplace_back(m2[c1], i);
    }

    int s = 0;
    for (int i = 0; i < sz(adj1); i++) {
        if (sz(adj1[i]) % 2) s = i;
    }

    vi ans = eulerWalk(adj1, n, s);
    if (ans.empty()) {
        s = 0;
        swap(m1, m2);
        for (int i = 0; i < sz(adj2); i++) {
            if (sz(adj2[i]) % 2) s = i;
        }
        ans = eulerWalk(adj2, n, s);
    }

    if (ans.empty()) return cout << "No\n", 0;
    vector<pii> rm(sz(m1));
    for (auto [pt, l] : m1) rm[l] = pt;

    cout << "Yes\n";
    for (int i = 0; i < n+1; i++) {
        auto [x, y] = rm[ans[i]];
        cout << x-100000 << ' ' << y-100000 << '\n';
    }
}

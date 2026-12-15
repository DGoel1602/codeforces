#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using vi = vector<int>;
using pii = pair<int, int>;
#define sz(a) (int)(a).size()

const ll mod = 1e9+7;
ll DP[2][600000];

struct DSU {
    int cmp;
    vector<int> p, _sz, cyc;
    DSU(int n): cmp(n), p(n), _sz(n, 1), cyc(n, 0) {
        iota(p.begin(), p.end(), 0);
    } 
    int find(int x) {
        if(x != p[x]) return p[x] = find(p[x]);
        return x;
    }
    int join(int a, int b) {
        a = find(a), b = find(b);
        if(a == b) {
            cyc[a]++;
            return false;
        }
        if(_sz[b] > _sz[a]) swap(a, b);
        p[b] = a;
        cmp--;
        _sz[a] += _sz[b];
        cyc[a] += cyc[b];
        return true;
    }
};

int n;

ll dp(int t, int u, int p, vector<vi>& adj) {
    ll& ans = DP[t][u];
    if (ans != -1) return ans;
    if (sz(adj[u]) == 1 && u < n && !t) return ans=0;
    ans = 0;
    if (t || u >= n) {
        ans = 1;
        for (auto v : adj[u]) {
            if (v == p) continue;
            ans *= dp(0, v, u, adj);
            ans %= mod;
        }
    }
    if (!t) {
        vector<ll> pfx; ll pd = 1;
        for (auto v : adj[u]) {
            if (v == p) continue;
            pfx.push_back(pd);
            pd *= dp(0, v, u, adj);
            pd %= mod;
        }
        pd = 1;
        for (int i = sz(adj[u]) - 1; i >= 0; i--) {
            int v = adj[u][i];
            if (v == p) continue;
            ll cur = ((pfx.back() * pd) % mod) * dp(1, v, u, adj);
            cur %= mod;
            ans = (ans + cur) % mod;
            pfx.pop_back();
            pd = (pd * dp(0, v, u, adj)) % mod;
        }
    }

    return ans;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    memset(DP, -1, sizeof(DP));

    cin >> n;

    vector<vi> adj(n);
    map<int, int> mp;
    for (int i = 0; i < n; i++) {
        int x, y;
        cin >> x >> y;
        x += 1e9+5;
        y -= 1e9+5;
        if (!mp.count(x)) {
            mp[x] = sz(adj);
            adj.emplace_back();
        }
        if (!mp.count(y)) {
            mp[y] = sz(adj);
            adj.emplace_back();
        }
        adj[i].push_back(mp[x]);
        adj[mp[x]].push_back(i);
        adj[i].push_back(mp[y]);
        adj[mp[y]].push_back(i);
    }

    DSU d(sz(adj));
    for (int i = 0; i < n; i++) {
        for (auto j : adj[i]) d.join(i, j);
    }

    ll ans = 1;
    for (int i = 0; i < n; i++) {
        if (i != d.find(i)) continue;
        if (d.cyc[i] > 1) ans = 0;
        else if (d.cyc[i] == 1) ans = (ans * 2) % mod;
        else ans = (ans * dp(0, i, i, adj)) % mod;
    }

    cout << ans << '\n';
}

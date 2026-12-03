
    #include <bits/stdc++.h>
    #include <assert.h>
    using namespace std;

    auto cuts(const auto& adj, int m) {
        int n = ssize(adj), num_bccs = 0, q = 0, s = 0;
        vector<int> bcc_id(m, -1), is_cut(n), tin(n), st(m);
        auto dfs = [&](auto&& self, int v, int p) -> int {
            int low = tin[v] = ++q;
            for (auto [u, e] : adj[v]) {
                assert(v != u);
                if (e == p) continue;
                if (tin[u] < tin[v]) st[s++] = e;
                int lu = -1;
                low = min(low, tin[u] ?: (lu = self(self, u, e)));
                if (lu >= tin[v]) {
                    is_cut[v] = p >= 0 || tin[v] + 1 < tin[u];
                    while (bcc_id[e] < 0) bcc_id[st[--s]] = num_bccs;
                    num_bccs++;
                }
            }
            return low;
        };
        for (int i = 0; i < n; i++)
            if (!tin[i]) dfs(dfs, i, -1);
        return tuple{num_bccs, bcc_id, is_cut};
    }

    auto block_vertex_tree(const auto& adj, int num_bccs,
        const vector<int>& bcc_id) {
        int n = ssize(adj);
        vector<basic_string<int>> bvt(n + num_bccs);
        vector<bool> vis(num_bccs);
        for (int i = 0; i < n; i++) {
            for (auto [_, e_id] : adj[i]) {
                int bccid = bcc_id[e_id];
                if (!vis[bccid]) {
                    vis[bccid] = 1;
                    bvt[i] += bccid + n;
                    bvt[bccid + n] += i;
                }
            }
            for (int bccid : bvt[i]) vis[bccid - n] = 0;
        }
        return bvt;
    }

    struct DSU {
        vector<int> sz, p;
        DSU(int n): sz(n, 1), p(n) {
            iota(p.begin(), p.end(), 0);
        }
        int find(int x) {
            if(p[x] != x) p[x] = find(p[x]);
            return p[x];
        }
        int join(int a, int b) {
            a = find(a), b = find(b);
            if(a == b) return false;
            if(sz[a] < sz[b]) swap(a, b);
            p[b] = a;
            sz[a] += sz[b];
            return true;
        }
    };

    void solve() {
        int n, m; cin >> n >> m;
        vector<vector<int>> adj2(n*m*2);
        vector<int> type(n*m*2);
        for(int i = 0; i<n*m*2; i++) {
            char c; cin >> c;
            type[i] = c-'0';
        }

        DSU dsu(n*m*2);
        auto add = [&](int u, int v) -> void {
            if(u < 0 || v < 0 || type[u] || type[v]) return;
            adj2[u].push_back(v);
            adj2[v].push_back(u);
            dsu.join(u, v);
        };
        auto make = [&](int u, int v, int ab) -> int { 
            if(u < 0 || u >= n || v < 0 || v >= m) return -1;
            return (u * m + v) * 2 + ab;
        };

        for(int i = 0; i<n; i++) {
            for(int j = 0; j<m; j++) {
                int f = make(i, j, 0), s = make(i, j, 1);
                int orient = (i+j)%2;
                add(f, s);
                if(orient == 0) {
                    add(make(i, j-1, 0), f);
                    add(make(i, j-1, 1), f);
                    add(make(i, j+1, 0), s);
                    add(make(i, j+1, 1), s);

                    add(make(i-1, j, 1), f);
                    add(make(i-1, j, 1), s);
                    add(make(i+1, j, 0), f);
                    add(make(i+1, j, 0), s);
                }
            }
        }

        int nn = n;
        auto prev = [&](int u) -> void { 
            int d2 = u/2;
            cout << (char)('a' + u%2) << " " << (d2 / m) + 1 << " " << (d2 % m) + 1;
        };
        // for(int i = 0; i<n*m*2; i++) {
        //         prev(i);
        //         cout << ": ";
        //         for(int x: adj2[i]) prev(x), cout << " ";
        //         cout << '\n';
        // }


        n = n*m*2;
        vector<vector<int>> comps(n);
        for(int i = 0; i<n; i++) comps[dsu.find(i)].push_back(i);

        // for(int i = 0; i<n; i++) if(!type[i] && dsu.find(i) == i) {
        //     prev(i); cout << ": ";
        //     for(int x: comps[i]) prev(x), cout << " ";
        //     cout << '\n';
        // }

        using A = array<int, 4>;
        auto plus = [&](A a, A b) -> A { return {a[0] + b[0], a[1] + b[1], a[2] + b[2], a[3] + b[3]}; };
        auto minus = [&](A a, A b) -> A { return {a[0] - b[0], a[1] - b[1], a[2] - b[2], a[3] - b[3]}; };

        for(int i = 0; i<n; i++) if(!type[i] && dsu.find(i) == i) {
            map<int, int> idxs;
            for(int j = 0; j<comps[i].size(); j++) idxs[comps[i][j]] = j;

            // cout << comps[i].size() << '\n';

            vector<A> adding(comps[i].size());
            for(int u = 0; u<comps[i].size(); u++) {
                int a = (comps[i][u]/2)/m, b = (comps[i][u]/2)%m, c = comps[i][u]%2, d = (a+b)%2;
                adding[u][0] += a == 0 && (!d || !c);
                adding[u][1] += a == nn-1 && (!d || c);
                adding[u][2] += b == 0 && (d || !c);
                adding[u][3] += b == m-1 && (d || c);

                // prev(comps[i][u]), cout << ": ";
                // cout << adding[u][0] << " " << adding[u][1] << " " << adding[u][2] << " " << adding[u][3] << '\n';
            }

            vector<basic_string<array<int, 2>>> adj(comps[i].size());
            int id = 0;
            for(int u = 0; u<comps[i].size(); u++) {
                for(int v: adj2[comps[i][u]]) {
                    v = idxs[v];
                    adj[u] += {v, id};
                    adj[v] += {u, id++};
                }
                // cout << '\n';
            }

            auto [num_bccs, bcc_id, is_cut] = cuts(adj, id);
            auto bvt = block_vertex_tree(adj, num_bccs, bcc_id);

            // cout << num_bccs << endl;
            bool fine = true;
            for(int j = 0; j<comps[i].size(); j++) {
                // prev(comps[i][j]);
                // cout << ": " << is_cut[j] << endl;
                if(bvt[j].size() > 1 && !is_cut[j]) fine = false;
            }

            if(!fine) continue;
            // if(*min_element(is_cut.begin(), is_cut.end()) == 0) continue;

            int amt = bvt.size();
            vector<A> ssz(amt);
            auto dfs = [&](int u, int p, auto&& dfs) -> A {
                if(u < comps[i].size()) ssz[u] = adding[u];
                for(int v: bvt[u]) if(v != p) ssz[u] = plus(ssz[u], dfs(v, u, dfs));
                return ssz[u];
            };
            dfs(0, -1, dfs);

            // cout << comps[i].size() << '\n';
            bool good = ssz[0][0] > 0 && ssz[0][1] > 0 && ssz[0][2] > 0 && ssz[0][3] > 0;
            for(int j = 0; j<amt; j++) {
                A aft = minus(ssz[0], ssz[j]);
                // cout << ssz[j][0] << " " << ssz[j][1] << " " << ssz[j][2] << " " << ssz[j][3] << '\n';
                // cout << aft[0] << " " << aft[1] << " " << aft[2] << " " << aft[3] << '\n';
                if(aft[0] > 0 && aft[1] > 0 && aft[2] > 0 && aft[3] > 0) good = false;
                if(j && ssz[j][0] > 0 && ssz[j][1] > 0 && ssz[j][2] > 0 && ssz[j][3] > 0) good = false;
            }
            if(good) return void(cout << comps[i].size() << '\n');
        } 
        cout << "NO MINIMAL CORRIDOR\n";
    }

    int main() {
        cin.tie(0)->sync_with_stdio(0);
        int t; cin >> t;
        while(t--) solve();
    }

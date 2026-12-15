#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define int ll
#define sz(a) (int)(a).size()
#define all(x) begin(x), end(x)

signed main() {
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    vector<int> bits = {8};
    while(bits.back() < n) bits.push_back(bits.back() + 8);
    bits.back() = n;

    int M = 100000;
    // map<int, int> orig;
    vector<pair<int, int>> a;
    vector<pair<int, int>> res;
    for(int i = 0; i<M; i++) { 
        ll x;
        cin >> x;
        a.push_back({x, i + 1});
        // orig[i+1] = x;
    }
    int cur = 1;
    for(int b: bits) {
        map<int, vector<pair<int, int>>> mp;
        for(auto [x, idx]: a) {
            mp[x & ((1LL << b) - 1)].push_back({x, idx});
        }
        vector<pair<int, int>> ot;
        for(auto &[ls, ints]: mp) {
            sort((ints).rbegin(), ints.rend());
            for(int i = 1; i<sz(ints); i+=2) {
                res.push_back({ints[i].second, ints[i-1].second});
                int add = (ints[i].first - ints[i-1].first + (1LL << n)) % (1LL << n);
                ot.push_back({add, M + (cur++)});
            }
        }
        swap(a, ot);
    }

    cout << res.size() << '\n';
    for(auto [a, b]: res) cout << a << " " << b << '\n';

    // int acur = 1;
    // for(auto [a, b]: res) {
    //     orig[M+acur] = (orig[a] - orig[b] + (1LL << n)) % (1LL << n);
    //     cout << a << " " << orig[a] << " " << b << " " << orig[b] << " " << orig[M+(acur++)] << '\n';
    // }
}

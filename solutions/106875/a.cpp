#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define sz(a) (int)(a).size()
#define all(x) begin(x), end(x)

int main() {
    cin.tie(0)->sync_with_stdio(0);
    int n, k;
    cin >> n >> k;

    vector<unordered_set<int>> s(k);
    vector<bool> seen(n+1, false);
    vector<bool> inc(n+1, false);

    for(int i = 0; i < k; i++) {
        int t; cin >> t;
        while(t--) {
            int x; cin >> x;
            s[i].insert(x);
            seen[x] = 1;
        }
    }
    int t; cin >> t;
    while(t--) {
        int x; cin >> x;
        inc[x] = true;
    }

    for(int i = 1; i <= n; i++) {
        if(!seen[i] && !inc[i])
            return (cout << "No\n", 0);
    }

    vector<int> res;
    vector<bool> inq(k, false);
    for(int r = 0; r < k; r++) {
        unordered_set<int> rem;
        for(int i = 0; i < k; i++) {
            if(inq[i]) continue;
            int in = 0, out = 0;
            for(auto x : s[i]) {
                if(inc[x]) in++;
                else out++;
            }
            
            bool good = (in == 0 || out == 0);
            if(good) {
                res.push_back((i+1) * (2*(in > 0)-1));
                inq[i] = true;
                for(auto x : s[i]) rem.insert(x);
            }
        }
        if(rem.empty()) break;

        for(int i = 0; i < k; i++) {
            for(auto x : rem) s[i].erase(x);
        }
    }

    for(int i = 0; i < k; i++) {
        if(!s[i].empty()) return (cout << "No\n", 0);
    }
    
    reverse(all(res));
    cout << "Yes\n";
    for(int x : res) {
        cout << ((x > 0) ? "U " : "\\ ");
        cout << abs(x) << ' ';
    }
    cout << '\n';
}

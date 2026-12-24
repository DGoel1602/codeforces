#include <bits/stdc++.h>
using namespace std;
using ll = long long;

mt19937 rng(time(NULL));

typedef unsigned long long ull;
ull modmul(ull a, ull b, ull M) {
    ll ret = a * b - M * ull(1.L / M * a * b);
    return ret + M * (ret < 0) - M * (ret >= (ll)M);
}
ull modpow(ull b, ull e, ull mod) {
    ull ans = 1;
    for(; e; b = modmul(b, b, mod), e /= 2)
        if(e & 1) ans = modmul(ans, b, mod);
    return ans;
}

bool isPrime(ull n) {
    if(n < 2 || n % 6 % 4 != 1) return (n | 1) == 3;
    ull A[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022},
        s = __builtin_ctzll(n-1), d = n >> s;
    for(ull a : A) {
        ull p = modpow(a % n, d, n), i = s;
        while(p != 1 && p != n-1 && a % n && i--)
            p = modmul(p, p, n);
        if(p != n-1 && i != s) return 0;
    }
    return 1;
}

void solve() {
    int n; ll p;
    cin >> n >> p;

    // int n = 16;
    // ll p = -1;
    // while(p == -1) {
    //     p = 0;
    //     for(int i = 0; i < n; i++) {
    //         if(i == 0) p = 10*p + (rng() % 9 + 1);
    //         else p = 10*p + (rng() % 10);
    //     }
    //     if(!isPrime(p)) p = -1;
    // }

    while(true) {
        vector<vector<int>> g(n, vector<int>(n));
        ll tmp = p;
        for(int i = n-1; i >= 0; i--) {
            g[0][i] = tmp % 10;
            tmp /= 10;
        }

        vector<int> ones = {1, 3, 7, 9};
        for(int i = 1; i < n-2; i++) {
            ll num = -1;
            while(num == -1) {
                num = 0;
                for(int j = 0; j < n; j++) {
                    int d;
                    if(j == 0) d = rng() % 9 + 1;
                    else if(j == n-1) d = ones[rng() % 4];
                    else d = rng() % 10;
                    num = 10*num + d;
                }
                if(!isPrime(num)) num = -1;
            }
            
            ll tmp = num;
            for(int j = n-1; j >= 0; j--) {
                g[i][j] = tmp % 10;
                tmp /= 10;
            }
        }

        vector<ll> cols(n);
        for(int j = 0; j < n; j++) {
            ll v = 0;
            for(int i = 0; i < n-2; i++) v = 10*v + g[i][j];
            cols[j] = v;
        }

        vector<vector<int>> ops(n);
        for(int j = 0; j < n; j++) {
            for(int i = 1 + 10*(j == 0); i <= 99; i++) {
                if(j == n-1) {
                    if(find(ones.begin(), ones.end(), i/10) == ones.end()) continue;
                    if(find(ones.begin(), ones.end(), i%10) == ones.end()) continue;
                }
                ll num = cols[j]*100 + i;
                if(!isPrime(num)) continue;
                ops[j].push_back(i);
            }
        }

        bool good = true;
        for(int i = 0; i < n; i++) {
            if(ops[i].empty()) good = false;
        }
        if(!good) continue;

        auto rec = [&](int x, auto &&rec) -> bool {
            if(x == n) {
                bool good = true;
                for(int i = n-2; i < n; i++) {
                    ll v = 0;
                    for(int j = 0; j < n; j++) v = 10*v + g[i][j];
                    if(!isPrime(v)) good = false;
                }
                return good;
            }

            for(int y : ops[x]) {
                g[n-2][x] = y/10, g[n-1][x] = y%10;
                if(rec(x+1, rec)) return true;
            }
            return false;
        };
        if(!rec(0, rec)) continue;

        for(int i = 0; i < n; i++) {
            for(int j = 0; j < n; j++) {
                cout << g[i][j];
            }
            cout << '\n';
        }
        return;
    }
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}

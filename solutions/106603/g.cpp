#include <bits/stdc++.h>
using namespace std;

#define int long long
const int mod = 998244353;

using vi = vector<int>;

const int sz = 200;
using B = bitset<sz>;
struct Basis {  
    B bas[sz], used[sz];
    int pos[sz];
    int add(B v, int idx) {
        B mask;
        for(int i = sz-1; i>=0; i--) if(v[i]) {
            if(bas[i] != 0) v ^= bas[i], mask ^= used[i];
            else { bas[i] = v; pos[i] = idx; mask[i] = 1; used[i] = mask; return 1; }
        }
        return 0;
    }
    set<int> make(B v) {
        B mask;
        for(int i = sz-1; i>=0; i--) if(v[i]) {
            if(bas[i] != 0) v ^= bas[i], mask ^= used[i];
            else return {};
        }
        set<int> res;
        for(int i = 0; i<sz; i++) if(mask[i]) res.insert(pos[i]);
        return res;
    }
};

int modpow(int b, int e) {
    int res = 1;
    for(; e; b=(b*b)%mod, e/=2)
        if(e & 1) res=(res*b)%mod;
    return res;
}

signed main() {
    cin.tie(0)->sync_with_stdio(0);
    vector<int> primes;
    for(int i = 2; i<=1000; i++) {
        for(int j = 2; j*j<=i; j++) if(i % j == 0) goto next;
        primes.push_back(i);
        next:;
    }

    int n; cin >> n;
    Basis basis;

    vi a(n);
    for(int i = 0; i<n; i++) {
        int x; cin >> x;
        a[i] = x;
    }
    sort(a.begin(), a.end(), [&](auto a, auto b) -> bool { return abs(a) > abs(b); });

    int res = 1;
    int neg = 0;
    vi in(n);
    vi ains;
    for(int i = 0; i<n; i++) {
        int x = a[i];
        int tneg = x < 0;
        x = abs(x);
        int ox = x;

        B bs;
        for(int j = 0; j<primes.size(); j++) {
            while(x % primes[j] == 0) x /= primes[j], bs[j] = bs[j] ^ 1;
        }
        if(basis.add(bs, i)) {
            res = (res * ox) % mod;
            neg ^= tneg;
            in[i] = 1;
            ains.push_back(i);
        }
    }

    if(!neg) return (cout << res << '\n', 0);

    using pii = pair<int, int>;
    auto bigger = [&](pii a, pii b) -> int {
        int c = a.first * b.second, d = b.first * a.second;
        return c > d; 
    };

    pair<int, int> ratio = {0, 1};
    int replace = 1;
    for(int i = 0; i<n; i++) if(!in[i]) {
        int x = a[i];
        x = abs(x);

        B bs;
        for(int j = 0; j<primes.size(); j++) {
            while(x % primes[j] == 0) x /= primes[j], bs[j] = bs[j] ^ 1;
        }
        set<int> making = basis.make(bs);
        for(int idx: ains) if(making.count(idx) && a[idx] > 0 != a[i] > 0) {
            int y = abs(a[i]), z = abs(a[idx]);
            if(bigger({y, z}, ratio)) ratio = {y, z}, replace = (y * modpow(z, mod-2)) % mod;
        }
    }

    if(ratio.first > 0) return (cout << (res * replace) % mod << '\n', 0);

    sort(a.begin(), a.end(), [&](auto a, auto b) -> bool { return abs(a) < abs(b); });
    res = 1;
    basis = Basis();
    for(int i = 0; i<n; i++) {
        int x = a[i];
        x = abs(x);
        int ox = x;

        B bs;
        for(int j = 0; j<primes.size(); j++) {
            while(x % primes[j] == 0) x /= primes[j], bs[j] = bs[j] ^ 1;
        }
        if(basis.add(bs, i)) res = (res * ox) % mod;
    }

    cout << (mod - res) % mod << '\n';
}

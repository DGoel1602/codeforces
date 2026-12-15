#include <bits/stdc++.h>
#include <assert.h>
using namespace std;

using ll = long long;
#define sz(x) (int)(x).size()

int main() {
    cin.tie(0)->sync_with_stdio(0);
    ll n, a, b; cin >> n >> a >> b;
    const int N = 1000;
    vector<ll> dp(N);

    for(int i = 0; i<N; i++) {
        vector<ll> freq(N+5);
        for(int j = i-1; j>=0; j--) {
            int diff = i - j;
            if(diff <= (a*i+b-1)/b) freq[dp[j]]++;
        }
        while(freq[dp[i]]) dp[i]++;
    }

    ll res = 0;
    for(int i = 0; i<n; i++) {
        ll x; cin >> x;
        while(x >= N) {
            if(((a)*x+b-1)/b > ((a)*(x-1)+b-1)/b) {
                res ^= (dp[x % b] + a * (x/b));
                goto next;
            }
            x = ((b-a)*(x-1))/b;
        }
        res ^= dp[x];
        next:;
    }
    cout << (res ? "Nic\n" : "Ben\n");
}

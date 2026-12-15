#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define sz(a) (int)(a).size()

#define int ll
const ll inf = 1e15;

vector<vector<ll>> matmul(vector<vector<ll>> &A, vector<vector<ll>> &B) {
    int n = sz(A);
    vector<vector<ll>> R(n, vector<ll>(n, inf));
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n; j++) {
            for(int k = 0; k < n; k++) {
                R[i][j] = min(R[i][j], A[i][k] + B[k][j]);
            }
        }
    }
    return R;
}

vector<vector<ll>> matexpo(vector<vector<ll>> A, ll e) {
    int n = sz(A);
    vector<vector<ll>> R(n, vector<ll>(n, inf));
    for(int i = 0; i < n; i++) R[i][i] = 0;

    for(; e > 0; A = matmul(A,A), e /= 2) {
        if(e & 1) R = matmul(R,A);
    }
    return R;
}

signed main() {
    cin.tie(0)->sync_with_stdio(0);
    ll n, k; cin >> n >> k;
    vector<ll> a(n);
    for(auto &x: a) cin >> x;

    const int siz = 20;
    auto get_val = [&](int i, int j) -> int {
        int val = a[i];
        return val - siz + j;
    };

    int as = siz * 2 + 1;
    vector<vector<vector<ll>>> prec(n, vector<vector<ll>>(as, vector<ll>(as)));
    for(int i = n-1; i>=0; i--) {
        for(int th = 0; th<as; th++) {
            for(int nx = 0; nx<as; nx++) {
                int a = get_val(i, th), b = get_val((i+1)%n, nx);
                prec[i][th][nx] = a > 0 && b > 0 && __gcd(a, b) == 1;
            }
        }
    }

    vector<vector<ll>> MAT(as, vector<ll>(as));
    for(int fix = 0; fix<as; fix++) {
        vector<vector<ll>> dp(n + 1, vector<ll>(as, inf));
        dp[n][fix] = 0;
        for(int i = n-1; i>=0; i--) {
            for(int th = 0; th<as; th++) {
                for(int nx = 0; nx<as; nx++) {
                    if(!prec[i][th][nx]) continue;
                    dp[i][th] = min(dp[i][th], abs(siz-th) + dp[i+1][nx]);
                }
            }
        }
        
        for(int i = 0; i<as; i++) MAT[i][fix] = dp[0][i];
    }

    MAT = matexpo(MAT, k);

    ll mn = inf;
    for(int i = 0; i<as; i++) mn = min(*min_element(MAT[i].begin(), MAT[i].end()), mn);
    cout << mn << '\n';
}

/*
0: 1000000000000000 1: 6 2: 5 3: 4 4: 3 5: 2 6: 1 7: 2 8: 3 9: 4 10: 5 11: 6 12: 7 
-2: 1000000000000000 -1: 1000000000000000 0: 1000000000000000 1: 3 2: 3 3: 1 4: 1 5: 1 6: 3 7: 3 8: 5 9: 5 10: 7 
2: 6 3: 5 4: 4 5: 3 6: 2 7: 1 8: 0 9: 1 10: 2 11: 3 12: 4 13: 5 14: 6 
0: 1000000000000000 1: 0 2: 1000000000000000 3: 1000000000000000 4: 1000000000000000 5: 1000000000000000 6: 1000000000000000 7: 1000000000000000 8: 1000000000000000 9: 1000000000000000 10: 1000000000000000 11: 1000000000000000 12: 1000000000000000 
5
*/

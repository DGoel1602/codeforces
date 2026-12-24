#include <bits/stdc++.h>
using namespace std;

using ll = long long;
#define int ll
using vi = vector<int>;
using vvi = vector<vi>;
using pii = pair<int, int>;
#define sz(x) (int)(x).size()
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i < b; ++i)

ll modpow(ll b, ll e, ll mod) {
	ll res = 1;
	for(; e; b=(b*b)%mod, e/=2)
		if(e & 1) res=(res*b)%mod;
	return res;
}

vvi matmul(vvi &A, vvi &B, ll mod) {
	int n = A.size();
	vvi C(n, vi(n, 0));
	for(int i = 0; i<n; i++) {
		for(int j = 0; j<n; j++) {
			for(int k = 0; k<n; k++) {
				C[i][j] = (C[i][j] + (A[i][k] * B[k][j]) % mod) % mod;
			}
		}
	}

	return C;
}

vvi matpow(vvi &A, ll e, ll mod) {
	int n = A.size();
	vvi res(n, vi(n, 0));
	for(int i = 0; i<n; i++) res[i][i] = 1;
	for(; e; A=matmul(A, A, mod), e/=2)
		if(e & 1) res = matmul(res, A, mod);

	return res;
}

void solve() {
	int n, k; cin >> n >> k;
	vvi mat(n, vi(n, 0));
	vi a(n);
	for(int &x: a) cin >> x;
	for(int i = 0; i<(n-1); i++) mat[i+1][i] = 1;
	for(int i = 0; i<n; i++) mat[i][n-1] = a[n-1-i];

	--k;
	if(k < n) return void(cout << a[k] << '\n');
	mat = matpow(mat, k - (n - 1), 1e9+6);

	ll res = 1;
	const ll MOD = 1e9+7;
	for(int i = 0; i<n; i++) res = (res * modpow(a[i], mat[i][n-1], MOD)) % MOD;
	cout << res << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t = 1;
	while(t--) solve();
}

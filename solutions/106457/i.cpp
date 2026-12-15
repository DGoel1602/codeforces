#include <bits/stdc++.h>
using namespace std;

#define int long long
#define all(x) (x).begin(), (x).end()
#define rep(i, a, b) for(int i = a; i<b; ++i)
#define sz(x) (int)(x).size()
using vi = vector<int>;

using pii = pair<int, int>;

pii merge(pii a, pii b) {
	 return {a.first+b.first, a.second+b.second};
}

const int mod = 998244353;
struct Node {
	int lo, hi, mid;
	Node *left, *right;
	vector<int> pref = {0}, pref_s = {0};
	Node(int l, int r, vi &a): lo(l), hi(r), mid((l+r)/2) {
		vi lf, ri;
		for(int x: a) {
			if(x < mid) {
				pref.push_back(pref.back() + 1);
				lf.push_back(x);
			} else {
				pref.push_back(pref.back());
				ri.push_back(x);
			}
			pref_s.push_back((pref_s.back() + x) % mod);
		}
		if(l == r - 1) return;
		left = new Node(lo, mid, lf);
		right = new Node(mid, hi, ri);
	};
	pair<int, int> query(int l, int r, int wl, int wr) {
		if(l >= hi || r <= lo) return {0, 0};
		if(r >= hi && l <= lo) return {(pref_s[wr] + mod - pref_s[wl]) % mod, wr - wl};
		int L = pref[wl], R = pref[wr];
		return merge(left->query(l, r, L, R), right->query(l, r, wl - L, wr - R));
	}
};

struct SuffixArray {
	vi sa, lcp;
	SuffixArray(string& s, int lim=256) { // or basic_string<int>
		int n = sz(s) + 1, k = 0, a, b;
		vi x(all(s)+1), y(n), ws(max(n, lim)), rank(n);
		sa = lcp = y, iota(all(sa), 0);
		for (int j = 0, p = 0; p < n; j = max(1LL, j * 2), lim = p) {
			p = j, iota(all(y), n - j);
			rep(i,0,n) if (sa[i] >= j) y[p++] = sa[i] - j;
			fill(all(ws), 0);
			rep(i,0,n) ws[x[i]]++;
			rep(i,1,lim) ws[i] += ws[i - 1];
			for (int i = n; i--;) sa[--ws[x[y[i]]]] = y[i];
			swap(x, y), p = 1, x[sa[0]] = 0;
			rep(i,1,n) a = sa[i - 1], b = sa[i], x[b] =
				(y[a] == y[b] && y[a + j] == y[b + j]) ? p - 1 : p++;
		}
		rep(i,1,n) rank[sa[i]] = i;
		for (int i = 0, j; i < n - 1; lcp[rank[i++]] = k)
			for (k && k--, j = sa[rank[i] - 1];
					s[i + k] == s[j + k]; k++);
	}
};

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int n; cin >> n;
	string s; cin >> s;
	SuffixArray sufarr(s);
	vi sa = sufarr.sa, lcp = sufarr.lcp;

	++n;
	stack<int> ms;
	vi left(n, 0), right(n, n);
	for(int i = 0; i<n; i++) {
		while(ms.size() && lcp[ms.top()] >= lcp[i]) ms.pop();
		if(ms.size()) left[i] = ms.top();
		ms.push(i);
	}
	ms = stack<int>();
	for(int i = n-1; i>=0; i--) {
		while(ms.size() && lcp[ms.top()] > lcp[i]) ms.pop();
		if(ms.size()) right[i] = ms.top();
		ms.push(i);
	}

	Node wt(0, n + 5, sa);
	int res = 0;
	for(int i = 1; i<n; i++) {
		int lf = left[i], ri = right[i];
		--ri;
		pair<int, int> lc = {lf, i-1}, rc = {i, ri};
		if(lc.second - lc.first > rc.second - rc.first) swap(lc, rc);
		for(int j = lc.first; j<=lc.second; j++) {
			auto [sum, cnt] = wt.query(0, sa[j], rc.first, rc.second + 1);
			auto [sum2, cnt2] = wt.query(sa[j], n+5, rc.first, rc.second + 1);

			res = (res + (lcp[i] * (cnt * sa[j] + mod - sum)) % mod) % mod;
			res = (res + (lcp[i] * (sum2 + mod - cnt2 * sa[j])) % mod) % mod;
		}
	}
	cout << res << '\n';
}

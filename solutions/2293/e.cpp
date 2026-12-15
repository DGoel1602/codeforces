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

typedef uint64_t ull;
struct H {
	ull x; H(ull x=0) : x(x) {}
	H operator+(H o) { return x + o.x + (x + o.x < x); }
	H operator-(H o) { return *this + ~o.x; }
	H operator*(H o) { auto m = (__uint128_t)x * o.x;
		return H((ull)m) + (ull)(m >> 64); }
	ull get() const { return x + !~x; }
	bool operator==(H o) const { return get() == o.get(); }
	bool operator<(H o) const { return get() < o.get(); }
};
static const H C = (ll)1e11+3;

H hashString(string& s){H h{}; for(char c:s) h=h*C+c;return h;}

void solve() {
	int n, m; cin >> n >> m;
	++m;
	vector<string> a(n);
	vector<H> hashes(n);
	for(int i = 0; i<n; i++) {
		cin >> a[i];
		a[i] += '0';
		for(int j = m-1; j>=1; j--) a[i][j] = '0' + ((a[i][j]-'0') ^ (a[i][j-1]-'0'));
		hashes[i] = hashString(a[i]);
	}

	vector<array<int, 2>> trie(1, {-1, -1});
	vector<int> cnts(1);
	vector<int> idxs(1);

	for(int i = 0; i<n; i++) {
		string &x = a[i];
		int cur = 0;
		for(char c: x) {
			if(trie[cur][c-'0'] != -1) cur = trie[cur][c-'0'];
			else {
				trie[cur][c-'0'] = sz(trie);
				cur = sz(trie);
				trie.push_back({-1, -1});
				cnts.push_back(0);
				idxs.push_back(0);
			}
		}
		idxs[cur] = i;
		cnts[cur]++;
	}

	vector<H> pows(1, 1);
	for(int i = 1; i<m; i++) pows.push_back(pows[i-1] * C);

	auto swp = [&](int i, int j, H h) -> H {
		if(a[i][j] == '1') return h - pows[m-1-j];
		else return h + pows[m-1-j];
	};

	ll ret = 0;

	auto dfs = [&](int u, int idx, auto&& dfs) -> unordered_map<ull, pair<int, int>> {
		unordered_map<ull, pair<int, int>> res;
		if(idx == m) {
			res.insert({hashes[idxs[u]].get(), {idxs[u], cnts[u]}});
			return res;
		}
		for(int v: trie[u]) if(v != -1) {
			unordered_map<ull, pair<int, int>> ch = dfs(v, idx+1, dfs);
			if(ch.size() > res.size()) swap(res, ch);
			for(auto [h, vals]: ch) {
				auto &[i, cnt] = vals;
				for(int ot = idx+1; ot<m; ot++) {
					ull swpd = swp(i, ot, swp(i, idx, hashes[i])).get();
					if(res.count(swpd)) ret += cnt * res[swpd].second;
				}
				res[h].first = i, res[h].second += cnt;
			}
		}
		return res;
	};

	dfs(0, 0, dfs);
	cout << ret << '\n';
}

signed main() {
	cin.tie(0)->sync_with_stdio(0);
	int t = 1;
	while(t--) solve();
}

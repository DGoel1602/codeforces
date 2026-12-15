#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<string> g;
vector<pair<int, int>> mov = {
	{-1, 0},
	{0, 1},
	{1, 0},
	{0, -1},
};

struct P {
	int x, y;
	P(int x=0, int y=0): x(x), y(y) {}
	P make_move(int c) {
		pair<int, int> dir = mov[c];
		int nx = x + dir.first, ny = y + dir.second;
		if(nx < 0 || nx >= n || ny < 0 || ny >= n) return {-1, -1};
		if(g[nx][ny] == '#') return {-1, -1};
		return P(nx, ny);
	}
	P make_move_stay(int c) {
		pair<int, int> dir = mov[c];
		int nx = x + dir.first, ny = y + dir.second;
		if(nx < 0 || nx >= n || ny < 0 || ny >= n) return P(x, y);
		if(g[nx][ny] == '#') return P(x, y);
		return P(nx, ny);
	}
	bool operator==(P o) const { return tie(x, y) == tie(o.x, o.y); }
};

int main() {
cin.tie(0)->sync_with_stdio(0);
	cin >> n >> m;
	g = vector<string>(n);
	for(string &x: g) cin >> x;

	string _mv; cin >> _mv;
	vector<int> mv;
	for(char c: _mv) {
		if(c == 'N') mv.push_back(0);
		if(c == 'S') mv.push_back(2);
		if(c == 'W') mv.push_back(3);
		if(c == 'E') mv.push_back(1);
	}

	vector<P> q, nq;
	vector<vector<bool>> valid(n, vector<bool>(n));
	for(int i = 0; i<n; i++) for(int j = 0; j<n; j++) if(g[i][j] == 'S')
		for(int st = 0; st<m; st++) {
			q.clear();
			int idx = st;
			q.push_back(P(i, j));

			while(!q.empty()) {
				nq.clear();
				int c2 = mv[(idx+m-1)%m];
				for(auto &cur: q) {
					if(idx == 0) valid[cur.x][cur.y] = 1;
					if(g[cur.x][cur.y] != 'S') if(cur.make_move_stay(c2) == cur) nq.push_back(cur);

					P from = cur.make_move((c2 + 2) % 4);
					if(from.x != -1 && g[from.x][from.y] != 'S') nq.push_back(from);
				}
				swap(q, nq);
				idx = (idx+m-1)%m;
			}
		}

	for(int i = 0; i<n; i++) {
		for(int j = 0; j<n; j++) cout << valid[i][j];
		cout << '\n';
	}
}

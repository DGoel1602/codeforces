#include <bits/stdc++.h>
#include <queue>
using namespace std;

#define int long long

signed main() {
	int n, m; cin >> n >> m;
	vector<vector<pair<int, int>>> adj(n*2);
	for(int i = 0; i<m; i++) {
		int u, v, w; cin >> u >> v >> w;
		--u; --v;
		adj[u].push_back({w, v});
		adj[n+u].push_back({w, n+v});
		adj[u].push_back({0, n+v});
	}
	priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> pq;
	vector<int> dist(n*2,1e18);
	dist[0] = 0;
	pq.push({0, 0});
	while(pq.size()) {
		auto [d, u] = pq.top(); pq.pop();
		if(dist[u] != d) continue;
		for(auto [w, v]: adj[u]) {
			if(d + w < dist[v]) {
				dist[v] = dist[u] + w;
				pq.push({dist[v], v});
			}
		}
	}
	if(dist[2*n-1] > 1e16) return (cout << "-1\n", 0);
	else cout << dist[2*n-1] << '\n';
}

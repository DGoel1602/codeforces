#include <bits/stdc++.h>
using namespace std;

int main() {
    const int maxc = 100;
    const int c1 = 101, c2 = 1e8;

    int n; cin >> n;
    vector<pair<int, int>> res(n, {maxc, maxc});
    for(int i = 0; i < maxc; i++) {
        cout << "? " << i << ' ' << c1 << endl;
        int k, x;
        cin >> k;
        for(int j = 0; j < k; j++) cin >> x;
        cout << "? " << i << ' ' << c2 << endl;

        cin >> k;
        set<int> ind;
        for(int j = 0; j < n; j++) ind.insert(j);

        for(int j = 0; j < k; j++) {
            int x; cin >> x;
            x--;
            if(x >= n) continue;
            ind.erase(x);
        }

        for(int g : ind) {
            res[g].first = i;
        }
    }

    for(int i = 0; i < maxc; i++) {
        cout << "? " << c1 << ' ' << i << endl;
        int k, x;
        cin >> k;
        for(int j = 0; j < k; j++) cin >> x;
        cout << "? " << c2 << ' ' << i << endl;

        cin >> k;
        set<int> ind;
        for(int j = 0; j < n; j++) ind.insert(j);

        for(int j = 0; j < k; j++) {
            int x; cin >> x;
            x--;
            if(x >= n) continue;
            ind.erase(x);
        }

        for(int g : ind) {
            res[g].second = i;
        }
    }

    cout << "!" << endl;
    for(auto x : res) {
        cout << x.first << ' ' << x.second << endl;
    }
}

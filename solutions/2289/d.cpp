#include <bits/stdc++.h>
using namespace std;

struct Node {
    int lo, hi, mid;
    int val = 0;
    Node* left, *right;
    Node(int l, int r) : lo(l), hi(r), mid((l+r)/2) {
        if(l == r - 1) return;
        left = new Node(lo, mid);
        right = new Node(mid, hi);
    }
    void update(int i) {
        if(lo == hi - 1) return void(val++);
        if(i < mid) left->update(i);
        else right->update(i);
        val = left->val + right->val;
    }
    int query(int l, int r) {
        if(l >= hi || r <= lo) return 0;
        if(r >= hi && l <= lo) return val;
        return left->query(l, r) + right->query(l, r);
    }
};


void solve() {
    int n; cin >> n;
    vector<long long> a(n);
    for(int i = 0; i<n; i++) {
        long long x; cin >> x;
        a[i] = (i ? a[i-1] : 0) + x;
    }
    if(*min_element(a.begin(), a.end()) < 0) return void(cout << "-1\n");

    vector<long long> cp(a);
    sort(cp.begin(), cp.end());
    cp.erase(unique(cp.begin(), cp.end()), cp.end());
    for(long long &x: a) x = lower_bound(cp.begin(), cp.end(), x) - cp.begin();

    long long res = 0;
    Node st(0, n+5);
    for(int x: a) {
        res += st.query(x+1, n+5);
        st.update(x);
    }
    cout << res << '\n';
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    int t; cin >> t;
    while(t--) solve();
}

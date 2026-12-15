#include <bits/stdc++.h>
using namespace std;
#define sz(a) (int)(a).size()

#define double long double

template <class T>
struct Point {
    typedef Point P;
    T x, y;
    explicit Point(T x=0, T y=0) : x(x), y(y) {}
    P operator+(P p) const { return P(x+p.x, y+p.y); }
    P operator-(P p) const { return P(x-p.x, y-p.y); }
    P operator*(T d) const { return P(x*d, y*d); }
    P operator/(T d) const { return P(x/d, y/d); }
    T dot(P p) const { return x*p.x + y*p.y; }
    T cross(P p) const { return x*p.y - y*p.x; }
    T cross(P a, P b) const { return (a-*this).cross(b-*this); }
    T dist2() const { return x*x + y*y; }
    double dist() const { return sqrt((double)dist2()); }
};
typedef Point<double> P;

double polygonArea(vector<P> &v) {
    double a = v.back().cross(v[0]);
    for(int i = 0; i < sz(v)-1; i++) a += v[i].cross(v[i+1]);
    return a;
}

int main() {
    cin.tie(0)->sync_with_stdio(0);
    int n; cin >> n;
    vector<double> circs;
    for(int i = 0; i<n; i++) {
        int k, h; cin >> k >> h;
        vector<P> pts(k);
        for(auto &p: pts) cin >> p.x >> p.y;
        P com;
        for(int i = 0; i<k; i++) {
            P a = pts[i], b = pts[(i+1)%k];
            P com_this = (a + b) / 3;
            double ar = a.cross(b);
            com = com + com_this * ar;
        }
        double s = polygonArea(pts);
        com = com / s;
        circs.push_back(com.dist() * abs(s)/2 * h);
    }
    sort(circs.begin(), circs.end());
    if(2 * circs.back() - 1e-10 > accumulate(circs.begin(), circs.end(), 0.0)) cout << "Imbalanced\n";
    else cout << "Balanced\n";
}

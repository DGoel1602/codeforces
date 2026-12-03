#include <bits/stdc++.h>
#include <assert.h>
using namespace std;

template <class T> int sgn(T x) { return (x > 0) - (x < 0); }
template<class T>
struct Point {
	typedef Point P;
	T x, y;
	explicit Point(T x=0, T y=0) : x(x), y(y) {}
	bool operator<(P p) const { return tie(x,y) < tie(p.x,p.y); }
	bool operator==(P p) const { return tie(x,y)==tie(p.x,p.y); }
	P operator+(P p) const { return P(x+p.x, y+p.y); }
	P operator-(P p) const { return P(x-p.x, y-p.y); }
	P operator*(T d) const { return P(x*d, y*d); }
	P operator/(T d) const { return P(x/d, y/d); }
	T dot(P p) const { return x*p.x + y*p.y; }
	T cross(P p) const { return x*p.y - y*p.x; }
	T cross(P a, P b) const { return (a-*this).cross(b-*this); }
	T dist2() const { return x*x + y*y; }
	double dist() const { return sqrt((double)dist2()); }
	// angle to x-axis in interval [-pi, pi]
	double angle() const { return atan2(y, x); }
	P unit() const { return *this/dist(); } // makes dist()=1
	P perp() const { return P(-y, x); } // rotates +90 degrees
	P normal() const { return perp().unit(); }
	// returns point rotated 'a' radians ccw around the origin
	P rotate(double a) const {
		return P(x*cos(a)-y*sin(a),x*sin(a)+y*cos(a)); }
	friend ostream& operator<<(ostream& os, P p) {
		return os << "(" << p.x << "," << p.y << ")"; }
};

using P = Point<double>;
using ll = long long;

typedef Point<double> P;
bool circleInter(P a,P b,double r1,double r2,pair<P, P>* out) {
	if (a == b) { assert(r1 != r2); return false; }
	P vec = b - a;
	double d2 = vec.dist2(), sum = r1+r2, dif = r1-r2,
	       p = (d2 + r1*r1 - r2*r2)/(d2*2), h2 = r1*r1 - p*p*d2;
	if (sum*sum < d2 || dif*dif > d2) return false;
	P mid = a + vec*p, per = vec.perp() * sqrt(fmax(0, h2) / d2);
	*out = {mid + per, mid - per};
	return true;
}

int main() {
    int n; cin >> n;
    vector<int> a(n);
    for(auto &x: a) cin >> x;
    P p; cin >> p.x >> p.y;
    cout << fixed << setprecision(12);

    vector<int> mn(n+1), mx(n+1);
    vector<int> cmx(n+1);
    for (int i = 0; i < n; i++) {
        mx[i+1] = mx[i] + a[i];
        cmx[i+1] = max(cmx[i], a[i]);
        mn[i+1] = max({0, 2 * cmx[i+1] - mx[i+1]});
    }

    if(p.dist() > (double)mx[n] || p.dist() < (double)mn[n]) {
        P cur;
        bool flag = false;
        P dir = (p == P() ? P(1, 0) : p.unit());
        for(int x: a){
            if(p.dist() > (double)mx[n]) cur = cur + dir * x;
            else {
                if(!flag && x == cmx[n]) flag = true, cur = cur + dir * x;
                else cur = cur - dir * x;
            }
            cout << cur.x << " " << cur.y << '\n';
        } 
        return 0;
    }

    vector<P> res;
    res.push_back(p);
    for(int i = n-1; i>=0; i--) {

        if (p == P()) {
            p = P(a[i], 0);
            if (i) res.push_back(p);
            continue;
        }

        pair<P, P> out;
        bool inter = circleInter(P(0, 0), p, mn[i], a[i], &out);
        if(inter) {
            p = out.first;
            goto next;
        }
        inter = circleInter(P(0, 0), p, mx[i], a[i], &out);
        if(inter) {
            p = out.first;
            goto next;
        }
        p = p + (P(0, 0)-p).unit() * a[i];

        next:;
        if(i) res.push_back(p);
    }

    reverse(res.begin(), res.end());
    for(auto p: res) cout << p.x << " " << p.y << '\n';
}

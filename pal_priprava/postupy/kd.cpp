#include <bits/stdc++.h>
using namespace std;
struct Bod { long long x, y; int id; };
// Statický k-d strom ve 2D; souřadnice včetně dotazů mezi -10^9 a 10^9.
// Vzdálenost je čtverec euklidovské vzdálenosti, vejde se do long long.
class KDStrom {
    vector<Bod> body;
    static long long osa(const Bod& b, int d) { return d == 0 ? b.x : b.y; }
    void sestav(int l, int r, int d) {
        if (l >= r) return;
        int m = l + (r-l)/2;
        nth_element(body.begin()+l, body.begin()+m, body.begin()+r,
            [d](const Bod& a, const Bod& b) { return make_pair(osa(a,d),a.id) < make_pair(osa(b,d),b.id); });
        sestav(l, m, 1-d); sestav(m+1, r, 1-d);
    }
    void hledej(int l, int r, int d, const Bod& q, pair<long long,int>& nej) const {
        if (l >= r) return;
        int m = l + (r-l)/2;
        long long dx = q.x-body[m].x, dy = q.y-body[m].y;
        nej = min(nej, make_pair(dx*dx+dy*dy, body[m].id));
        long long rozdil = osa(q,d)-osa(body[m],d);
        if (rozdil < 0) {
            hledej(l,m,1-d,q,nej);
            if (rozdil*rozdil <= nej.first) hledej(m+1,r,1-d,q,nej);
        } else {
            hledej(m+1,r,1-d,q,nej);
            if (rozdil*rozdil <= nej.first) hledej(l,m,1-d,q,nej);
        }
    }
public:
    explicit KDStrom(vector<Bod> vstup): body(move(vstup)) { sestav(0,body.size(),0); }
    // Při shodě vybere nejmenší ID. Prázdný strom = nullopt.
    optional<pair<long long,int>> nejblizsi(long long x, long long y) const {
        if (body.empty()) return nullopt;
        pair<long long,int> nej = {LLONG_MAX, INT_MAX};
        hledej(0,body.size(),0,{x,y,-1},nej);
        return nej;
    }
};
int main() {
    KDStrom strom({{0,0,0},{4,0,1},{0,5,2}});
    auto vysledek = strom.nejblizsi(3,0);
    if (vysledek) cout << vysledek->second << ' ' << vysledek->first << '\n'; // ID 1, vzdálenost² 1
    else cout << "nenalezeno\n";
    return 0;
}

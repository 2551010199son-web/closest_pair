// 3_chia_de_tri_nlogn.cpp - CHIA DE TRI TOI UU, tron (merge) theo y
// Do phuc tap O(n log n):  T(n) = 2T(n/2) + O(n)
// Chuong trinh hoi: so diem n, roi tung diem thu 1, 2, ..., n (nhap "x y")
// Output: khoang cach nho nhat va cap diem tuong ung
#define _CRT_SECURE_NO_WARNINGS
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;

struct Point { ll x, y; };

ll dist2(const Point& a, const Point& b) {
    ll dx = a.x - b.x, dy = a.y - b.y;
    return dx * dx + dy * dy;
}

struct Result { ll d2; Point A, B; };
Result emptyResult() { Result r; r.d2 = (ll)9e18; r.A = Point{0, 0}; r.B = Point{0, 0}; return r; }
void update(Result& r, const Point& a, const Point& b) {
    ll d = dist2(a, b);
    if (d < r.d2) { r.d2 = d; r.A = a; r.B = b; }
}
static vector<Point> tmp, strip;

bool cmpX(const Point& a, const Point& b) { return a.x != b.x ? a.x < b.x : a.y < b.y; }
bool cmpY(const Point& a, const Point& b) { return a.y < b.y; }

// Vao: p[l..r) da sap theo x.   Ra: p[l..r) da sap theo y (nho tron hai nua)
// Tra ve cap gan nhat trong doan; d = min(d_trai, d_phai).
Result rec(vector<Point>& p, int l, int r) {
    int n = r - l;
    Result best = emptyResult();
    if (n <= 3) {
        for (int i = l; i < r; i++)
            for (int j = i + 1; j < r; j++) update(best, p[i], p[j]);
        sort(p.begin() + l, p.begin() + r, cmpY);
        return best;
    }
    int m = l + n / 2;
    ll midx = p[m].x;  // PHAI lay truoc khi de quy, vi de quy lam xao tron p theo y
    best = rec(p, l, m);
    Result right = rec(p, m, r);
    if (right.d2 < best.d2) best = right;

    // Tron hai nua (da sap theo y) thanh mang sap theo y: chi ton O(n)
    merge(p.begin() + l, p.begin() + m, p.begin() + m, p.begin() + r, tmp.begin() + l, cmpY);
    copy(tmp.begin() + l, tmp.begin() + r, p.begin() + l);

    // Duyet theo y; moi diem trong dai giua chi so voi vai diem ngay truoc (toi da 7)
    strip.clear();
    for (int i = l; i < r; i++) {
        ll dx = p[i].x - midx;
        if (dx * dx < best.d2) {
            for (int j = (int)strip.size() - 1; j >= 0; j--) {
                ll dy = p[i].y - strip[j].y;
                if (dy * dy >= best.d2) break;
                update(best, p[i], strip[j]);
            }
            strip.push_back(p[i]);
        }
    }
    return best;
}

int main() {
    int n;
    printf("Nhap so diem n (n >= 2): ");
    if (scanf("%d", &n) != 1 || n < 2) {
        printf("So diem khong hop le!\n");
        return 0;
    }
    vector<Point> p(n);
    for (int i = 0; i < n; i++) {
        printf("Nhap diem thu %d (x y): ", i + 1);
        if (scanf("%lld %lld", &p[i].x, &p[i].y) != 2) {
            printf("Du lieu khong hop le!\n");
            return 0;
        }
    }
    printf("\n");

    tmp.resize(n);
    sort(p.begin(), p.end(), cmpX);  // sap theo x mot lan
    Result res = rec(p, 0, n);
    printf("Khoang cach nho nhat = %.6f (binh phuong = %lld)\n", sqrt((double)res.d2), res.d2);
    printf("Cap diem: (%lld, %lld) va (%lld, %lld)\n", res.A.x, res.A.y, res.B.x, res.B.y);
    return 0;
}

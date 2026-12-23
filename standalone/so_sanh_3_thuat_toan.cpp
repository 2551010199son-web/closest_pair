// so_sanh_3_thuat_toan.cpp - Chay 3 thuat toan tren CUNG mot bo du lieu va so sanh
//   1) Vet can                         O(n^2)
//   2) Chia de tri (sap lai dai giua)  O(n log^2 n)
//   3) Chia de tri toi uu (tron theo y) O(n log n)
// Ket qua in ra: khoang cach nho nhat, cap diem, thoi gian (ms), so phep toan co ban
// va co khop nhau hay khong.
// "Phep toan co ban" = so lan tinh khoang cach giua 2 diem + so lan so sanh khi sap xep/tron.
#define _CRT_SECURE_NO_WARNINGS
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <random>
#include <string>
#include <vector>
using namespace std;
typedef long long ll;

struct Point { ll x, y; };

static ll ops;            // bo dem phep toan co ban
static bool counting = false;  // chi dem o lan chay rieng, khong dem khi do thoi gian

ll dist2(const Point& a, const Point& b) {
    if (counting) ops++;
    ll dx = a.x - b.x, dy = a.y - b.y;
    return dx * dx + dy * dy;
}

bool cmpX(const Point& a, const Point& b) {
    if (counting) ops++;
    return a.x != b.x ? a.x < b.x : a.y < b.y;
}
bool cmpY(const Point& a, const Point& b) {
    if (counting) ops++;
    return a.y < b.y;
}

struct Result {
    ll d2 = (ll)9e18;
    Point A{0, 0}, B{0, 0};
    void update(const Point& a, const Point& b) {
        ll d = dist2(a, b);
        if (d < d2) { d2 = d; A = a; B = b; }
    }
};

// ===================== 1) VET CAN O(n^2) =====================
Result bruteForce(vector<Point> p) {
    Result r;
    int n = (int)p.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) r.update(p[i], p[j]);
    return r;
}

// ============ 2) CHIA DE TRI, SAP LAI DAI GIUA O(n log^2 n) ============
// d = min(d_trai, d_phai): moi nua de quy tra ve ket qua RIENG (khong dung chung bien toan cuc)
Result rec2(vector<Point>& p, int l, int r) {
    int n = r - l;
    Result best;
    if (n <= 3) {
        for (int i = l; i < r; i++)
            for (int j = i + 1; j < r; j++) best.update(p[i], p[j]);
        return best;
    }
    int m = l + n / 2;
    ll midx = p[m].x;
    best = rec2(p, l, m);
    Result right = rec2(p, m, r);
    if (right.d2 < best.d2) best = right;
    vector<Point> strip;
    for (int i = l; i < r; i++) {
        ll dx = p[i].x - midx;
        if (dx * dx < best.d2) strip.push_back(p[i]);
    }
    sort(strip.begin(), strip.end(), cmpY);  // SAP XEP LAI o moi buoc
    for (int i = 0; i < (int)strip.size(); i++)
        for (int j = i + 1; j < (int)strip.size(); j++) {
            ll dy = strip[j].y - strip[i].y;
            if (dy * dy >= best.d2) break;
            best.update(strip[i], strip[j]);
        }
    return best;
}
Result closestDC(vector<Point> p) {
    sort(p.begin(), p.end(), cmpX);
    return rec2(p, 0, (int)p.size());
}

// ============ 3) CHIA DE TRI TOI UU, TRON THEO Y O(n log n) ============
static vector<Point> tmp3, strip3;
Result rec3(vector<Point>& p, int l, int r) {
    int n = r - l;
    Result best;
    if (n <= 3) {
        for (int i = l; i < r; i++)
            for (int j = i + 1; j < r; j++) best.update(p[i], p[j]);
        sort(p.begin() + l, p.begin() + r, cmpY);
        return best;
    }
    int m = l + n / 2;
    ll midx = p[m].x;
    best = rec3(p, l, m);
    Result right = rec3(p, m, r);
    if (right.d2 < best.d2) best = right;
    merge(p.begin() + l, p.begin() + m, p.begin() + m, p.begin() + r, tmp3.begin() + l, cmpY);
    copy(tmp3.begin() + l, tmp3.begin() + r, p.begin() + l);
    strip3.clear();
    for (int i = l; i < r; i++) {
        ll dx = p[i].x - midx;
        if (dx * dx < best.d2) {
            for (int j = (int)strip3.size() - 1; j >= 0; j--) {
                ll dy = p[i].y - strip3[j].y;
                if (dy * dy >= best.d2) break;
                best.update(p[i], strip3[j]);
            }
            strip3.push_back(p[i]);
        }
    }
    return best;
}
Result closestDCOpt(vector<Point> p) {
    sort(p.begin(), p.end(), cmpX);
    tmp3.assign(p.size(), Point{0, 0});
    return rec3(p, 0, (int)p.size());
}

// ===================== DO VA IN KET QUA =====================
struct Row {
    const char* name;
    bool ran;
    Result res;
    double ms;
    ll ops;
};

Row run(const char* name, const function<Result(vector<Point>)>& f, const vector<Point>& p) {
    Row row{name, true, Result(), 0, 0};
    // Lan 1: chay co DEM phep toan (khong dung de do thoi gian)
    ops = 0;
    counting = true;
    row.res = f(p);
    counting = false;
    row.ops = ops;
    // Cac lan sau: chay KHONG dem, do thoi gian, lay lan nhanh nhat de giam nhieu
    int reps = p.size() <= 5000 ? 200 : (p.size() <= 200000 ? 5 : 3);
    if (string(name) == "Vet can" && p.size() > 20000) reps = 1;
    double best = 1e300;
    for (int i = 0; i < reps; i++) {
        auto t0 = chrono::steady_clock::now();
        Result r = f(p);
        auto t1 = chrono::steady_clock::now();
        (void)r;
        best = min(best, chrono::duration<double, milli>(t1 - t0).count());
    }
    row.ms = best;
    return row;
}

int main() {
    printf("=== SO SANH 3 THUAT TOAN TIM CAP DIEM GAN NHAT ===\n");
    printf("1. Nhap tay\n2. Sinh ngau nhien\nChon (1/2): ");
    int mode;
    if (scanf("%d", &mode) != 1) return 0;

    vector<Point> p;
    int n;
    if (mode == 1) {
        printf("Nhap so diem n (n >= 2): ");
        if (scanf("%d", &n) != 1 || n < 2) { printf("So diem khong hop le!\n"); return 0; }
        p.resize(n);
        for (int i = 0; i < n; i++) {
            printf("Nhap diem thu %d (x y): ", i + 1);
            if (scanf("%lld %lld", &p[i].x, &p[i].y) != 2) { printf("Du lieu khong hop le!\n"); return 0; }
        }
    } else {
        printf("Nhap so diem n (n >= 2): ");
        if (scanf("%d", &n) != 1 || n < 2) { printf("So diem khong hop le!\n"); return 0; }
        unsigned seed;
        printf("Nhap seed (vd 1): ");
        if (scanf("%u", &seed) != 1) return 0;
        mt19937_64 rng(seed);
        p.resize(n);
        for (auto& q : p) {
            q.x = (ll)(rng() % 10000000ULL);
            q.y = (ll)(rng() % 10000000ULL);
        }
    }

    vector<Row> rows;
    if (n <= 200000)
        rows.push_back(run("Vet can", bruteForce, p));
    else {
        printf("\n(n > 200000: bo qua vet can vi se chay rat lau)\n");
        rows.push_back(Row{"Vet can", false, Result(), 0, 0});
    }
    rows.push_back(run("Chia de tri O(n log^2 n)", closestDC, p));
    rows.push_back(run("Chia de tri toi uu O(n log n)", closestDCOpt, p));

    printf("\nn = %d diem  (thoi gian = lan chay nhanh nhat trong vai lan do)\n", n);
    printf("%-30s %-14s %-14s %-16s\n", "Thuat toan", "Khoang cach", "Thoi gian(ms)", "So phep toan");
    for (auto& r : rows) {
        if (!r.ran) { printf("%-30s %-14s %-14s %-16s\n", r.name, "-", "-", "-"); continue; }
        printf("%-30s %-14.6f %-14.3f %-16lld\n", r.name, sqrt((double)r.res.d2), r.ms, r.ops);
    }

    // Kiem tra 3 ket qua co khop khong
    bool match = true;
    ll ref = -1;
    for (auto& r : rows)
        if (r.ran) {
            if (ref < 0) ref = r.res.d2;
            else if (r.res.d2 != ref) match = false;
        }
    printf("\nKet qua cac thuat toan %s.\n", match ? "KHOP NHAU" : "LECH NHAU (co loi!)");
    for (auto& r : rows)
        if (r.ran) {
            printf("Cap diem (%s): (%lld, %lld) va (%lld, %lld)\n", r.name, r.res.A.x, r.res.A.y,
                   r.res.B.x, r.res.B.y);
            break;
        }

    // Ty le so voi thuat toan toi uu
    if (rows[2].ms > 0)
        printf("\nSo voi chia de tri toi uu: chia de tri (sap lai) cham gap %.2f lan\n", rows[1].ms / rows[2].ms);
    if (rows[0].ran && rows[2].ms > 0)
        printf("So voi chia de tri toi uu: vet can cham gap %.1f lan\n", rows[0].ms / rows[2].ms);
    return 0;
}

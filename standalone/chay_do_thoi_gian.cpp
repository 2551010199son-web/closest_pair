// chay_do_thoi_gian.cpp - Chay 3 thuat toan tren cac TEP TEST va GHI THOI GIAN CHAY ra tep CSV
//
// Doc cac tep test co ten:  <loai>_n<kich_thuoc>_s<seed>.txt   (vd: random_n1000_s3.txt)
// trong mot thu muc (sinh bang chuong trinh sinh du lieu), moi tep: dong 1 la n,
// n dong tiep theo moi dong "x y" (so nguyen).
//
// Ket qua ghi ra CSV (moi dong = 1 lan do cua 1 thuat toan tren 1 tep):
//   algorithm,type,n,seed,time_ms,ops,d2
//   - time_ms : thoi gian TRUNG BINH mot lan chay (khong tinh thoi gian doc tep va sao chep
//               du lieu); neu mot lan chay < 50 ms thi chay lap de giam nhieu
//   - ops     : so phep toan co ban (so lan tinh khoang cach + so lan so sanh khi sap xep/tron)
//   - d2      : binh phuong khoang cach nho nhat (3 thuat toan phai trung nhau)
// Dinh dang CSV nay dung chung voi chuong trinh ve do thi (src/plot.cpp).
#define _CRT_SECURE_NO_WARNINGS
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <iostream>
#include <string>
#include <vector>
using namespace std;
typedef long long ll;

struct Point { ll x, y; };

static ll ops = 0;             // bo dem phep toan co ban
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
    void update(const Point& a, const Point& b) {
        ll d = dist2(a, b);
        if (d < d2) d2 = d;
    }
};

// ---------------- 1) VET CAN O(n^2) ----------------
Result bruteForce(vector<Point> p) {
    Result r;
    int n = (int)p.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) r.update(p[i], p[j]);
    return r;
}

// ---------------- 2) CHIA DE TRI, SAP LAI DAI GIUA O(n log^2 n) ----------------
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

// ---------------- 3) CHIA DE TRI TOI UU, TRON THEO Y O(n log n) ----------------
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

// ---------------- DOC TEP VA DO THOI GIAN ----------------
bool docTep(const string& path, vector<Point>& p) {
    FILE* f = fopen(path.c_str(), "r");
    if (!f) return false;
    int n;
    if (fscanf(f, "%d", &n) != 1 || n < 2) { fclose(f); return false; }
    p.resize(n);
    for (int i = 0; i < n; i++)
        if (fscanf(f, "%lld %lld", &p[i].x, &p[i].y) != 2) { fclose(f); return false; }
    fclose(f);
    return true;
}

static volatile ll g_sink = 0;  // ngan trinh bien dich bo lenh chay

typedef Result (*Algo)(vector<Point>);

// Tra ve (thoi gian trung binh ms, so phep toan, d2)
void doThoiGian(Algo f, const vector<Point>& base, double& ms, ll& soPhepToan, ll& d2, int toiDaLap) {
    // Lan 1: chay co DEM phep toan (khong dung de do thoi gian)
    ops = 0;
    counting = true;
    Result r = f(base);
    counting = false;
    soPhepToan = ops;
    d2 = r.d2;

    // Cac lan sau: chay KHONG dem, do thoi gian
    auto mot_lan = [&]() {
        vector<Point> v = base;  // sao chep NGOAI vung do
        auto t0 = chrono::steady_clock::now();
        Result x = f(v);
        auto t1 = chrono::steady_clock::now();
        g_sink = g_sink + x.d2;
        return chrono::duration<double, milli>(t1 - t0).count();
    };
    double tong = mot_lan();
    int lan = 1;
    if (tong < 50.0) {  // chay nhanh thi lap lai de giam nhieu
        int them = (int)min((double)toiDaLap, ceil(50.0 / max(tong, 1e-4)));
        for (int i = 0; i < them; i++) { tong += mot_lan(); lan++; }
    }
    ms = tong / lan;
}

int main() {
    printf("=== CHAY CHUONG TRINH VA GHI THOI GIAN CHAY ===\n");
    string folder, out;
    int maxBrute;
    printf("Thu muc chua cac tep test (vi du data): ");
    cin >> folder;
    printf("Ten tep CSV de ghi ket qua (vi du ketqua.csv): ");
    cin >> out;
    printf("Kich thuoc n lon nhat cho VET CAN (vi du 100000; qua lon se chay rat lau): ");
    cin >> maxBrute;
    if (cin.fail()) { printf("Du lieu nhap khong hop le!\n"); return 0; }

    FILE* fo = fopen(out.c_str(), "w");
    if (!fo) { printf("Khong mo duoc tep %s de ghi!\n", out.c_str()); return 0; }
    fprintf(fo, "algorithm,type,n,seed,time_ms,ops,d2\n");

    const int muc[] = {100, 500, 1000, 2000, 5000, 10000, 20000, 50000, 100000, 200000, 500000, 1000000};
    const char* loai[] = {"random", "line", "grid"};
    const char* tenAlgo[] = {"brute", "dc", "dcopt"};
    Algo algo[] = {bruteForce, closestDC, closestDCOpt};

    int soTep = 0, soLechKetQua = 0;
    for (int n : muc)
        for (const char* t : loai)
            for (int seed = 1; seed <= 5; seed++) {
                string path = folder + "/" + t + "_n" + to_string(n) + "_s" + to_string(seed) + ".txt";
                vector<Point> p;
                if (!docTep(path, p)) continue;  // khong co tep nay thi bo qua
                soTep++;
                ll d2Chuan = -1;
                printf("%-24s", (string(t) + "_n" + to_string(n) + "_s" + to_string(seed)).c_str());
                for (int a = 0; a < 3; a++) {
                    if (a == 0 && n > maxBrute) { printf("  vet_can: bo qua"); continue; }
                    double ms; ll sp, d2;
                    int toiDaLap = (a == 0 && n > 20000) ? 0 : 1000;
                    doThoiGian(algo[a], p, ms, sp, d2, toiDaLap);
                    if (d2Chuan < 0) d2Chuan = d2;
                    else if (d2 != d2Chuan) soLechKetQua++;
                    fprintf(fo, "%s,%s,%d,%d,%.6f,%lld,%lld\n", tenAlgo[a], t, n, seed, ms, sp, d2);
                    printf("  %s: %.3f ms", tenAlgo[a], ms);
                }
                printf("\n");
                fflush(fo);
            }
    fclose(fo);

    if (soTep == 0) {
        printf("\nKhong tim thay tep test nao trong thu muc '%s'!\n", folder.c_str());
        printf("(Ten tep phai dang random_n1000_s1.txt, hay sinh bang chuong trinh sinh du lieu.)\n");
        return 0;
    }
    printf("\nDa do %d tep. Ket qua ghi vao: %s\n", soTep, out.c_str());
    if (soLechKetQua == 0) printf("Ket qua cua cac thuat toan KHOP NHAU tren moi tep.\n");
    else printf("CANH BAO: %d truong hop cac thuat toan cho ket qua LECH NHAU (co loi)!\n", soLechKetQua);
    return 0;
}

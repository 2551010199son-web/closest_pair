// test_correct.cpp - Kiem thu tinh dung cua 3 giai thuat.
// Dung:  ./test_correct [thu_muc_test_nho]      (mac dinh tests/small)
//
// Nhom 1: cac tep tests/small/*.in kem dap an *.ans (binh phuong khoang cach)
// Nhom 2: 3000 bo ngau nhien nho (n = 2..101), nhieu khoang toa do khac nhau
//         (gom ca truong hop trung diem, cung hang, da sap xep san)
// Nhom 3: cac bo lon (n = 20000) moi loai du lieu, doi chieu voi vet can
// Moi lan kiem tra: ca 3 giai thuat phai cho CUNG d2, va cap diem tra ve phai
// thuc su co khoang cach bang d2.
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <string>

#include "gen.hpp"

using namespace cp;
namespace fs = std::filesystem;

static int total = 0, passed = 0;

static bool consistent(const Result& r) { return dist2(r.a, r.b) == r.d2; }

// expected < 0: khong co dap an san, lay ket qua vet can lam chuan
static bool check(const std::string& name, const std::vector<Point>& pts, double expected,
                  bool verbose) {
    NoCount c;
    std::vector<Point> v1 = pts, v2 = pts;
    Result rb = bruteForce(pts, c);
    Result r1 = closestDC(v1, c);
    Result r2 = closestDCOpt(v2, c);
    double want = expected >= 0 ? expected : rb.d2;
    bool ok = rb.d2 == want && r1.d2 == want && r2.d2 == want && consistent(rb) &&
              consistent(r1) && consistent(r2);
    ++total;
    if (ok) ++passed;
    if (!ok || verbose)
        std::printf("[%s] %s  (mong doi d2=%.0f | brute=%.0f dc=%.0f dcopt=%.0f)\n",
                    ok ? "PASS" : "FAIL", name.c_str(), want, rb.d2, r1.d2, r2.d2);
    return ok;
}

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : "tests/small";

    // ---- Nhom 1: tep co dap an san
    std::printf("== Nhom 1: test nho co dap an da biet (%s)\n", dir.c_str());
    std::vector<fs::path> ins;
    if (fs::exists(dir))
        for (auto& e : fs::directory_iterator(dir))
            if (e.path().extension() == ".in") ins.push_back(e.path());
    std::sort(ins.begin(), ins.end());
    if (ins.empty()) std::printf("(!) Khong tim thay tep .in nao trong %s\n", dir.c_str());
    for (auto& in : ins) {
        std::ifstream fi(in);
        std::ifstream fa(fs::path(in).replace_extension(".ans"));
        int n;
        double ans;
        fi >> n;
        std::vector<Point> pts(n);
        for (auto& q : pts) fi >> q.x >> q.y;
        if (!(fa >> ans)) {
            std::printf("[FAIL] thieu tep .ans cho %s\n", in.filename().string().c_str());
            ++total;
            continue;
        }
        check(in.filename().string(), pts, ans, true);
    }

    // ---- Nhom 2: ngau nhien nho
    std::printf("== Nhom 2: 3000 bo ngau nhien nho (so voi vet can)\n");
    std::mt19937_64 rng(20261229);
    const int ranges[] = {1, 2, 5, 10, 100, 1000000};
    int fail2 = 0;
    for (int t = 0; t < 3000; ++t) {
        int n = 2 + (int)(rng() % 100);
        int R = ranges[rng() % 6];
        std::vector<Point> pts(n);
        for (auto& q : pts) {
            q.x = (double)(rng() % (R + 1));
            q.y = (double)(rng() % (R + 1));
        }
        if (t % 5 == 0)  // da sap theo x
            std::sort(pts.begin(), pts.end(),
                      [](const Point& a, const Point& b) { return a.x < b.x; });
        if (t % 7 == 0)  // cung hang doc
            for (auto& q : pts) q.x = 3;
        if (t % 11 == 0)  // cung hang ngang
            for (auto& q : pts) q.y = 3;
        if (!check("random_small#" + std::to_string(t), pts, -1, false)) ++fail2;
    }
    if (!fail2) std::printf("[PASS] 3000/3000 bo ngau nhien nho\n");

    // ---- Nhom 3: bo lon
    std::printf("== Nhom 3: bo lon n = 20000 (3 loai x 5 seed)\n");
    const DataType types[] = {DataType::Random, DataType::Line, DataType::Grid};
    for (DataType t : types)
        for (int seed = 1; seed <= 5; ++seed) {
            std::string name = std::string(typeName(t)) + "_n20000_s" + std::to_string(seed);
            check(name, generate(t, 20000, seed), -1, false);
        }
    std::printf("[PASS/FAIL tong] bo lon da kiem tra xong\n");

    std::printf("\nTONG KET: %d/%d bo kiem thu dat\n", passed, total);
    return passed == total ? 0 : 1;
}

// main.cpp - Chay mot giai thuat tren mot tep du lieu.
// Dung:  ./closest <brute|dc|dcopt> <tep_du_lieu>
// Dinh dang tep: dong 1 la n; n dong tiep theo, moi dong "x y".
#include <chrono>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>

#include "closest.hpp"

using namespace cp;

static bool readPoints(const char* path, std::vector<Point>& pts) {
    std::ifstream in(path);
    if (!in) return false;
    int n;
    if (!(in >> n)) return false;
    pts.resize(n);
    for (int i = 0; i < n; ++i)
        if (!(in >> pts[i].x >> pts[i].y)) return false;
    return true;
}

int main(int argc, char** argv) {
    if (argc < 3) {
        std::fprintf(stderr, "Dung: %s <brute|dc|dcopt> <tep_du_lieu>\n", argv[0]);
        return 1;
    }
    std::vector<Point> pts;
    if (!readPoints(argv[2], pts)) {
        std::fprintf(stderr, "Khong doc duoc tep %s\n", argv[2]);
        return 1;
    }
    std::string algo = argv[1];
    auto run = [&](auto& counter) {
        std::vector<Point> v = pts;
        if (algo == "brute") return bruteForce(v, counter);
        if (algo == "dc") return closestDC(v, counter);
        return closestDCOpt(v, counter);
    };
    if (algo != "brute" && algo != "dc" && algo != "dcopt") {
        std::fprintf(stderr, "Giai thuat phai la brute, dc hoac dcopt\n");
        return 1;
    }

    DoCount cnt;
    Result r = run(cnt);
    NoCount nc;
    auto t0 = std::chrono::steady_clock::now();
    Result r2 = run(nc);
    auto t1 = std::chrono::steady_clock::now();
    double ms = std::chrono::duration<double, std::milli>(t1 - t0).count();
    (void)r2;

    std::printf("algo=%s n=%zu\n", algo.c_str(), pts.size());
    std::printf("d2=%.0f d=%.6f\n", r.d2, std::sqrt(r.d2));
    std::printf("pair=(%.0f,%.0f)-(%.0f,%.0f)\n", r.a.x, r.a.y, r.b.x, r.b.y);
    std::printf("ops=%lld time_ms=%.3f\n", cnt.ops, ms);
    return 0;
}

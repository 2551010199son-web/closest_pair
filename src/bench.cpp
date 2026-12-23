// bench.cpp - Do thoi gian va so phep toan cua 3 giai thuat, xuat CSV tho.
// Dung:  ./bench <tep_csv_dau_ra> [--max-brute N] [--max-n N]
//
// Moi (giai thuat, loai du lieu, n, seed) la mot dong CSV:
//   algorithm,type,n,seed,time_ms,ops,d2,max_neighbors
// - time_ms : thoi gian TRUNG BINH mot lan chay (khong tinh thoi gian sao chep
//             du lieu dau vao); neu mot lan chay < 50 ms thi chay lap de giam nhieu.
// - ops     : so phep toan co ban (xem closest.hpp), do o lan chay rieng co dem.
// - d2      : binh phuong khoang cach tim duoc (3 giai thuat phai trung nhau).
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>

#include "gen.hpp"

using namespace cp;

static volatile double g_sink = 0;

using Runner = std::function<Result(std::vector<Point>&)>;

static double nowMs() {
    return std::chrono::duration<double, std::milli>(
               std::chrono::steady_clock::now().time_since_epoch())
        .count();
}

static double measure(const Runner& run, const std::vector<Point>& base) {
    auto once = [&]() {
        std::vector<Point> v = base;  // sao chep NGOAI vung do
        double t0 = nowMs();
        Result r = run(v);
        double t1 = nowMs();
        g_sink = g_sink + r.d2;
        return t1 - t0;
    };
    double total = once();
    int reps = 1;
    if (total < 50.0) {
        int extra = (int)std::min(1000.0, std::ceil(50.0 / std::max(total, 1e-4)));
        for (int i = 0; i < extra; ++i) {
            total += once();
            ++reps;
        }
    }
    return total / reps;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "Dung: %s <csv_dau_ra> [--max-brute N] [--max-n N]\n", argv[0]);
        return 1;
    }
    int maxBrute = 100000, maxN = 1000000;
    for (int i = 2; i + 1 < argc; ++i) {
        if (!std::strcmp(argv[i], "--max-brute")) maxBrute = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--max-n")) maxN = std::atoi(argv[i + 1]);
    }
    FILE* out = std::fopen(argv[1], "w");
    if (!out) {
        std::fprintf(stderr, "Khong mo duoc %s\n", argv[1]);
        return 1;
    }
    std::fprintf(out, "algorithm,type,n,seed,time_ms,ops,d2,max_neighbors\n");

    const int sizes[] = {100, 500, 1000, 2000, 5000, 10000, 20000, 50000, 100000,
                         200000, 500000, 1000000};
    const DataType types[] = {DataType::Random, DataType::Line, DataType::Grid};

    struct Algo {
        const char* name;
        Runner plain;
        std::function<Result(std::vector<Point>&, DoCount&)> counted;
        int maxN;
    };
    NoCount nc;
    std::vector<Algo> algos = {
        {"brute", [&](std::vector<Point>& v) { return bruteForce(v, nc); },
         [](std::vector<Point>& v, DoCount& c) { return bruteForce(v, c); }, maxBrute},
        {"dc", [&](std::vector<Point>& v) { return closestDC(v, nc); },
         [](std::vector<Point>& v, DoCount& c) { return closestDC(v, c); }, maxN},
        {"dcopt", [&](std::vector<Point>& v) { return closestDCOpt(v, nc); },
         [](std::vector<Point>& v, DoCount& c) { return closestDCOpt(v, c); }, maxN},
    };

    int bad = 0;
    for (int n : sizes) {
        if (n > maxN) continue;
        for (DataType t : types) {
            for (int seed = 1; seed <= 5; ++seed) {
                std::vector<Point> base = generate(t, n, seed);
                double ref = -1;
                for (auto& a : algos) {
                    if (n > a.maxN) continue;
                    DoCount c;
                    std::vector<Point> v = base;
                    Result r = a.counted(v, c);
                    double ms = measure(a.plain, base);
                    if (ref < 0) ref = r.d2;
                    if (r.d2 != ref) {
                        std::fprintf(stderr, "!!! KET QUA LECH: %s %s n=%d seed=%d (%.0f vs %.0f)\n",
                                     a.name, typeName(t), n, seed, r.d2, ref);
                        ++bad;
                    }
                    std::fprintf(out, "%s,%s,%d,%d,%.6f,%lld,%.0f,%lld\n", a.name, typeName(t),
                                 n, seed, ms, c.ops, r.d2, c.maxNeighbors);
                    std::fflush(out);
                }
            }
            std::fprintf(stderr, "xong n=%d type=%s\n", n, typeName(t));
        }
    }
    std::fclose(out);
    if (bad) {
        std::fprintf(stderr, "CANH BAO: %d truong hop ket qua khong khop\n", bad);
        return 2;
    }
    std::fprintf(stderr, "Hoan tat: moi ket qua cua 3 giai thuat deu khop nhau.\n");
    return 0;
}

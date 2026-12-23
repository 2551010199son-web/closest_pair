// gen_tests.cpp - Sinh san cac tep test vao thu muc tests/data
// Dung:  ./gen_tests <thu_muc_dich> [--max-n N]
// Ten tep: <loai>_n<kich_thuoc>_s<seed>.txt   (vd: random_n1000_s3.txt)
// Moi muc kich thuoc co 3 loai x 5 seed = 15 bo du lieu.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

#include "gen.hpp"

using namespace cp;

int main(int argc, char** argv) {
    if (argc < 2) {
        std::fprintf(stderr, "Dung: %s <thu_muc_dich> [--max-n N]\n", argv[0]);
        return 1;
    }
    std::string dir = argv[1];
    int maxN = 100000;
    for (int i = 2; i + 1 < argc; ++i)
        if (!std::strcmp(argv[i], "--max-n")) maxN = std::atoi(argv[i + 1]);

    const int sizes[] = {100, 500, 1000, 2000, 5000, 10000, 20000, 50000, 100000,
                         200000, 500000, 1000000};
    const DataType types[] = {DataType::Random, DataType::Line, DataType::Grid};
    int files = 0;
    for (int n : sizes) {
        if (n > maxN) continue;
        for (DataType t : types) {
            for (int seed = 1; seed <= 5; ++seed) {
                std::vector<Point> p = generate(t, n, seed);
                std::string path = dir + "/" + typeName(t) + "_n" + std::to_string(n) +
                                   "_s" + std::to_string(seed) + ".txt";
                FILE* f = std::fopen(path.c_str(), "w");
                if (!f) {
                    std::fprintf(stderr, "Khong mo duoc %s (thu muc da ton tai chua?)\n",
                                 path.c_str());
                    return 1;
                }
                std::fprintf(f, "%d\n", n);
                for (const Point& q : p) std::fprintf(f, "%.0f %.0f\n", q.x, q.y);
                std::fclose(f);
                ++files;
            }
        }
    }
    std::printf("Da sinh %d tep vao %s\n", files, dir.c_str());
    return 0;
}

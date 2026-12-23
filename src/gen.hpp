// gen.hpp - Sinh du lieu test co seed co dinh (tai tao duoc tren moi may).
// Chi dung so nguyen tu mt19937_64 va phep chia lay du nen ket qua giong nhau
// tren moi trinh bien dich (khong dung uniform_real_distribution / std::shuffle
// vi chung phu thuoc cai dat cua thu vien).
//
// Ba loai du lieu:
//   random : diem ngau nhien deu trong [0, 10^7)^2             (truong hop trung binh)
//   line   : tat ca diem cung x, y khac nhau, cach nhau >= 7    (xau nhat cho dai giua:
//            moi diem deu nam trong dai giua o moi muc de quy)
//   grid   : luoi vuong deu (buoc 10) da xao tron               (tot nhat cho dai giua:
//            dai giua chi chua ~sqrt(n) diem, nhieu cap bang nhau)
#pragma once
#include <cmath>
#include <cstdint>
#include <random>
#include <string>
#include <vector>

#include "closest.hpp"

namespace cp {

enum class DataType { Random = 0, Line = 1, Grid = 2 };

inline const char* typeName(DataType t) {
    switch (t) {
        case DataType::Random: return "random";
        case DataType::Line: return "line";
        case DataType::Grid: return "grid";
    }
    return "?";
}

inline bool parseType(const std::string& s, DataType& t) {
    if (s == "random") { t = DataType::Random; return true; }
    if (s == "line") { t = DataType::Line; return true; }
    if (s == "grid") { t = DataType::Grid; return true; }
    return false;
}

inline std::vector<Point> generate(DataType t, int n, uint64_t seed) {
    std::mt19937_64 rng(seed * 1000003ULL + (uint64_t)n * 7919ULL + (uint64_t)t * 104729ULL);
    std::vector<Point> p(n);
    const uint64_t M = 10000000ULL;

    auto shuffleIdx = [&](std::vector<int>& idx) {  // Fisher-Yates tu viet
        for (int i = n - 1; i > 0; --i) {
            int j = (int)(rng() % (uint64_t)(i + 1));
            std::swap(idx[i], idx[j]);
        }
    };

    if (t == DataType::Random) {
        for (int i = 0; i < n; ++i) {
            p[i].x = (double)(rng() % M);
            p[i].y = (double)(rng() % M);
        }
    } else if (t == DataType::Line) {
        std::vector<int> idx(n);
        for (int i = 0; i < n; ++i) idx[i] = i;
        shuffleIdx(idx);
        for (int i = 0; i < n; ++i) {
            p[i].x = (double)(M / 2);
            p[i].y = 7.0 * idx[i];
        }
    } else {  // Grid
        int side = (int)std::ceil(std::sqrt((double)n));
        std::vector<int> idx(n);
        for (int i = 0; i < n; ++i) idx[i] = i;
        shuffleIdx(idx);
        for (int i = 0; i < n; ++i) {
            p[i].x = 10.0 * (idx[i] % side);
            p[i].y = 10.0 * (idx[i] / side);
        }
    }
    return p;
}

}  // namespace cp

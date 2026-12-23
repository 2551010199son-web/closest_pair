// closest.hpp - Ba giai thuat tim cap diem gan nhat (De 12)
//   1) bruteForce : vet can,                         O(n^2)
//   2) closestDC  : chia de tri, sap xep lai moi buoc, O(n log^2 n)
//   3) closestDCOpt: chia de tri toi uu (merge theo y), O(n log n)
//
// Moi giai thuat nhan them mot "bo dem" C (NoCount hoac DoCount) de dem so
// phep toan co ban. Khi dung NoCount, loi goi c.add() duoc trinh bien dich
// loai bo hoan toan nen khong anh huong den thoi gian do.
//
// Quy uoc "phep toan co ban" = so lan tinh khoang cach giua 2 diem
//                            + so lan so sanh khi sap xep / tron (merge).
#pragma once
#include <algorithm>
#include <cmath>
#include <limits>
#include <vector>

namespace cp {

struct Point {
    double x, y;
};

struct Result {
    double d2;   // binh phuong khoang cach nho nhat (INF neu n < 2)
    Point a, b;  // cap diem dat khoang cach nho nhat
};

inline constexpr double INF = std::numeric_limits<double>::infinity();

inline Result emptyResult() { return Result{INF, {0, 0}, {0, 0}}; }

inline double dist2(const Point& a, const Point& b) {
    double dx = a.x - b.x, dy = a.y - b.y;
    return dx * dx + dy * dy;
}

// ---------------------------------------------------------------- bo dem
struct NoCount {
    inline void add(long long) {}
    inline void nb(long long) {}
};

struct DoCount {
    long long ops = 0;           // tong so phep toan co ban
    long long maxNeighbors = 0;  // so diem lan can lon nhat phai xet trong dai giua
    inline void add(long long k) { ops += k; }
    inline void nb(long long k) {
        if (k > maxNeighbors) maxNeighbors = k;
    }
};

// ------------------------------------------------------- 1) VET CAN O(n^2)
template <class C>
Result bruteRange(const Point* p, int n, C& c) {
    Result best = emptyResult();
    for (int i = 0; i + 1 < n; ++i) {
        c.add(n - 1 - i);  // so cap (i, j) voi j > i
        for (int j = i + 1; j < n; ++j) {
            double d = dist2(p[i], p[j]);
            if (d < best.d2) best = Result{d, p[i], p[j]};
        }
    }
    return best;
}

template <class C>
Result bruteForce(const std::vector<Point>& p, C& c) {
    return bruteRange(p.data(), (int)p.size(), c);
}

// ------------------------------------- 2) CHIA DE TRI O(n log^2 n)
// Sap xep theo x mot lan. O moi buoc, dai giua duoc SAP XEP LAI theo y.
template <class C>
Result dcRec(std::vector<Point>& a, int l, int r, C& c) {
    int n = r - l;
    if (n <= 3) return bruteRange(&a[l], n, c);

    int m = l + n / 2;
    double midx = a[m].x;
    Result best = dcRec(a, l, m, c);
    Result right = dcRec(a, m, r, c);
    if (right.d2 < best.d2) best = right;

    // Dai giua: cac diem co |x - midx| < d
    std::vector<Point> strip;
    for (int i = l; i < r; ++i) {
        double dx = a[i].x - midx;
        if (dx * dx < best.d2) strip.push_back(a[i]);
    }
    std::sort(strip.begin(), strip.end(), [&](const Point& p, const Point& q) {
        c.add(1);
        return p.y < q.y;
    });
    int s = (int)strip.size();
    for (int i = 0; i < s; ++i) {
        for (int j = i + 1; j < s; ++j) {
            double dy = strip[j].y - strip[i].y;
            if (dy * dy >= best.d2) break;
            c.add(1);
            double d = dist2(strip[i], strip[j]);
            if (d < best.d2) best = Result{d, strip[i], strip[j]};
        }
    }
    return best;
}

// p bi sap xep lai (tham so tham chieu de khong ton chi phi sao chep)
template <class C>
Result closestDC(std::vector<Point>& p, C& c) {
    if (p.size() < 2) return emptyResult();
    std::sort(p.begin(), p.end(), [&](const Point& u, const Point& v) {
        c.add(1);
        if (u.x != v.x) return u.x < v.x;
        return u.y < v.y;
    });
    return dcRec(p, 0, (int)p.size(), c);
}

// --------------------------------- 3) CHIA DE TRI TOI UU O(n log n)
// Moi lan de quy tra ve mang a[l..r) da SAP XEP THEO y (tron 2 nua o O(n)),
// nen khong phai sap xep lai dai giua.
template <class C>
Result dcOptRec(std::vector<Point>& a, std::vector<Point>& tmp,
                std::vector<Point>& strip, int l, int r, C& c) {
    int n = r - l;
    if (n <= 3) {
        Result res = bruteRange(&a[l], n, c);
        std::sort(a.begin() + l, a.begin() + r, [&](const Point& p, const Point& q) {
            c.add(1);
            return p.y < q.y;
        });
        return res;
    }

    int m = l + n / 2;
    double midx = a[m].x;  // phai lay TRUOC khi de quy lam xao tron a
    Result best = dcOptRec(a, tmp, strip, l, m, c);
    Result right = dcOptRec(a, tmp, strip, m, r, c);
    if (right.d2 < best.d2) best = right;

    // Tron hai nua (da sap theo y) -> a[l..r) sap theo y
    int i = l, j = m, k = l;
    while (i < m && j < r) {
        c.add(1);
        if (a[j].y < a[i].y)
            tmp[k++] = a[j++];
        else
            tmp[k++] = a[i++];
    }
    while (i < m) tmp[k++] = a[i++];
    while (j < r) tmp[k++] = a[j++];
    std::copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);

    // Duyet theo y; moi diem chi so voi cac diem truoc no trong dai giua
    // co hieu y < d  (toi da 7 diem).
    strip.clear();
    for (int t = l; t < r; ++t) {
        double dx = a[t].x - midx;
        if (dx * dx < best.d2) {
            long long cnt = 0;
            for (int q = (int)strip.size() - 1; q >= 0; --q) {
                double dy = a[t].y - strip[q].y;
                if (dy * dy >= best.d2) break;
                c.add(1);
                ++cnt;
                double d = dist2(a[t], strip[q]);
                if (d < best.d2) best = Result{d, a[t], strip[q]};
            }
            c.nb(cnt);
            strip.push_back(a[t]);
        }
    }
    return best;
}

template <class C>
Result closestDCOpt(std::vector<Point>& p, C& c) {
    if (p.size() < 2) return emptyResult();
    std::sort(p.begin(), p.end(), [&](const Point& u, const Point& v) {
        c.add(1);
        if (u.x != v.x) return u.x < v.x;
        return u.y < v.y;
    });
    std::vector<Point> tmp(p.size());
    std::vector<Point> strip;
    strip.reserve(p.size());
    return dcOptRec(p, tmp, strip, 0, (int)p.size(), c);
}

}  // namespace cp

// 1_vet_can.cpp - VET CAN, do phuc tap O(n^2)
// Chuong trinh hoi: so diem n, roi tung diem thu 1, 2, ..., n (nhap "x y")
// Output: khoang cach nho nhat va cap diem tuong ung
#define _CRT_SECURE_NO_WARNINGS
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

// Xet moi cap (i, j) voi i < j, giu cap co binh phuong khoang cach nho nhat
ll bruteForce(const vector<Point>& p, Point& A, Point& B) {
    ll best = -1;
    int n = (int)p.size();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++) {
            ll d = dist2(p[i], p[j]);
            if (best < 0 || d < best) { best = d; A = p[i]; B = p[j]; }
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

    Point A, B;
    ll d2 = bruteForce(p, A, B);
    printf("Khoang cach nho nhat = %.6f (binh phuong = %lld)\n", sqrt((double)d2), d2);
    printf("Cap diem: (%lld, %lld) va (%lld, %lld)\n", A.x, A.y, B.x, B.y);
    return 0;
}

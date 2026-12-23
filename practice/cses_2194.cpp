// CSES 2194 - Minimum Euclidean Distance
// Input : n (2 <= n <= 2*10^5), roi n dong "x y" (|x|,|y| <= 10^9)
// Output: BINH PHUONG khoang cach nho nhat (so nguyen)
// Giai thuat: chia de tri toi uu, O(n log n). Dung so nguyen 64 bit:
// dx^2 + dy^2 <= 8*10^18 < 9.22*10^18 nen khong tran.
#include <algorithm>
#include <climits>
#include <cstdio>
#include <vector>
#ifdef _WIN32
#include <io.h>
#define STDIN_IS_TTY (_isatty(_fileno(stdin)) != 0)
#else
#include <unistd.h>
#define STDIN_IS_TTY (isatty(0) != 0)
#endif
using namespace std;
typedef long long ll;

struct P { ll x, y; };
static vector<P> a, tmp, strip;
static ll best = LLONG_MAX;

static inline ll d2(const P& p, const P& q) {
    ll dx = p.x - q.x, dy = p.y - q.y;
    return dx * dx + dy * dy;
}

// a[l..r) da sap theo x khi vao; khi ra da sap theo y
static void rec(int l, int r) {
    int n = r - l;
    if (n <= 3) {
        for (int i = l; i < r; i++)
            for (int j = i + 1; j < r; j++) best = min(best, d2(a[i], a[j]));
        sort(a.begin() + l, a.begin() + r, [](const P& p, const P& q) { return p.y < q.y; });
        return;
    }
    int m = l + n / 2;
    ll midx = a[m].x;  // lay truoc khi de quy lam xao tron
    rec(l, m);
    rec(m, r);
    merge(a.begin() + l, a.begin() + m, a.begin() + m, a.begin() + r, tmp.begin() + l,
          [](const P& p, const P& q) { return p.y < q.y; });
    copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);

    strip.clear();
    for (int i = l; i < r; i++) {
        ll dx = a[i].x - midx;
        if (dx * dx < best) {
            for (int j = (int)strip.size() - 1; j >= 0; j--) {
                ll dy = a[i].y - strip[j].y;
                if (dy * dy >= best) break;
                best = min(best, d2(a[i], strip[j]));
            }
            strip.push_back(a[i]);
        }
    }
}

int main() {
    const bool tty = STDIN_IS_TTY;  // chi hien loi nhac khi go tay; nop len CSES thi im lang
    int n;
    if (tty) printf("Nhap so diem n (n >= 2): ");
    if (scanf("%d", &n) != 1) return 0;
    a.resize(n);
    tmp.resize(n);
    for (int i = 0; i < n; i++) {
        if (tty) printf("Nhap diem thu %d (x y): ", i + 1);
        if (scanf("%lld %lld", &a[i].x, &a[i].y) != 2) return 0;
    }
    sort(a.begin(), a.end(), [](const P& p, const P& q) { return p.x != q.x ? p.x < q.x : p.y < q.y; });
    rec(0, n);
    if (tty) printf("Binh phuong khoang cach nho nhat = ");
    printf("%lld\n", best);
    return 0;
}

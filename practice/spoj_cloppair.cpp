// SPOJ CLOPPAIR - Closest Point Pair
// Input : N (2 <= N <= 50000), roi N dong "X Y" (|X|,|Y| <= 10^6), cac diem phan biet
// Output: "a b c" - chi so (tinh tu 0) cua cap gan nhat voi a < b, c la khoang cach
//         lam tron dung 6 chu so thap phan.
// Giai thuat: chia de tri toi uu, O(n log n); tinh bang so nguyen, chi lay can o buoc in.
#include <algorithm>
#include <climits>
#include <cmath>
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

struct P { ll x, y; int id; };
static vector<P> a, tmp, strip;
static ll best = LLONG_MAX;
static int ba = -1, bb = -1;

static inline ll d2(const P& p, const P& q) {
    ll dx = p.x - q.x, dy = p.y - q.y;
    return dx * dx + dy * dy;
}
static inline void upd(const P& p, const P& q) {
    ll d = d2(p, q);
    if (d < best) { best = d; ba = p.id; bb = q.id; }
}
static bool byY(const P& p, const P& q) { return p.y < q.y; }

static void rec(int l, int r) {
    int n = r - l;
    if (n <= 3) {
        for (int i = l; i < r; i++)
            for (int j = i + 1; j < r; j++) upd(a[i], a[j]);
        sort(a.begin() + l, a.begin() + r, byY);
        return;
    }
    int m = l + n / 2;
    ll midx = a[m].x;
    rec(l, m);
    rec(m, r);
    merge(a.begin() + l, a.begin() + m, a.begin() + m, a.begin() + r, tmp.begin() + l, byY);
    copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);

    strip.clear();
    for (int i = l; i < r; i++) {
        ll dx = a[i].x - midx;
        if (dx * dx < best) {
            for (int j = (int)strip.size() - 1; j >= 0; j--) {
                ll dy = a[i].y - strip[j].y;
                if (dy * dy >= best) break;
                upd(a[i], strip[j]);
            }
            strip.push_back(a[i]);
        }
    }
}

int main() {
    const bool tty = STDIN_IS_TTY;  // chi hien loi nhac khi go tay; nop len SPOJ thi im lang
    int n;
    if (tty) printf("Nhap so diem n (n >= 2): ");
    if (scanf("%d", &n) != 1) return 0;
    a.resize(n);
    tmp.resize(n);
    for (int i = 0; i < n; i++) {
        if (tty) printf("Nhap diem thu %d (x y): ", i + 1);
        if (scanf("%lld %lld", &a[i].x, &a[i].y) != 2) return 0;
        a[i].id = i;
    }
    sort(a.begin(), a.end(), [](const P& p, const P& q) { return p.x != q.x ? p.x < q.x : p.y < q.y; });
    rec(0, n);
    if (ba > bb) swap(ba, bb);
    if (tty) printf("Hai diem gan nhat (chi so tu 0), khoang cach: ");
    printf("%d %d %.6f\n", ba, bb, sqrt((double)best));
    return 0;
}

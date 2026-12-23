// plot.cpp - Ve do thi bang C++ thuan (xuat SVG), khong can Python.
// Dung:  ./plot <raw.csv> <thu_muc_dau_ra>
//
// Dau ra:
//   brute.svg, dc.svg, dcopt.svg  - mot do thi rieng cho moi giai thuat (thoi gian + so phep toan),
//                                   co duong ly thuyet c*f(n) da nhan hang so
//   compare_time.svg, compare_ops.svg - so sanh chung 3 giai thuat (moi loai du lieu 1 o)
//   summary.csv  - bang tong hop (trung binh / min / max theo n)
//   fit.txt      - he so mu thuc nghiem (do doc tren do thi log-log) va hang so c
//
// Duong ly thuyet: brute ~ n^2, dc ~ n*log2(n)^2, dcopt ~ n*log2(n).
// Hang so c = trung binh nhan cua y/f(n) tren du lieu 'random' voi n >= 1000.
// Moi do thi dung thang log-log; duong lien = trung binh 5 bo, vung to = min-max.
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <functional>
#include <map>
#include <numeric>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

using namespace std;
namespace fs = std::filesystem;

// ----------------------------------------------------------------- du lieu
struct Series {
    vector<double> n, mean, lo, hi;
};

using Key = tuple<string, string, int>;  // (giai thuat, loai du lieu, n)
static map<Key, pair<vector<double>, vector<double>>> g_data;  // -> (time_ms[], ops[])

static const vector<string> ALGOS = {"brute", "dc", "dcopt"};
static const vector<string> TYPES = {"random", "line", "grid"};

static map<string, string> ALGO_NAME = {
    {"brute", "Vét cạn"},
    {"dc", "Chia để trị (sắp xếp lại mỗi bước)"},
    {"dcopt", "Chia để trị tối ưu (trộn theo y)"}};
static map<string, string> TYPE_NAME = {
    {"random", "Ngẫu nhiên (trung bình)"},
    {"line", "Cùng một đường thẳng (xấu nhất cho dải giữa)"},
    {"grid", "Lưới đều (tốt nhất cho dải giữa)"}};
// Bang mau phan loai: xanh duong, cam, xanh ngoc (co dinh thu tu)
static map<string, string> TYPE_COL = {{"random", "#257de0"}, {"line", "#f47230"}, {"grid", "#00b894"}};
static map<string, string> ALGO_COL = {{"brute", "#257de0"}, {"dc", "#f47230"}, {"dcopt", "#00b894"}};
static const char* INK = "#191919";
static const char* INK2 = "#666666";
static const char* GRIDC = "#e7e7e7";

static map<string, pair<function<double(double)>, string>> THEORY = {
    {"brute", {[](double n) { return n * n; }, "n²"}},
    {"dc", {[](double n) { double l = log2(n); return n * l * l; }, "n·log²n"}},
    {"dcopt", {[](double n) { return n * log2(n); }, "n·log n"}}};

static bool loadCsv(const string& path) {
    ifstream f(path);
    if (!f) return false;
    string line;
    getline(f, line);  // tieu de
    while (getline(f, line)) {
        if (line.empty()) continue;
        vector<string> c;
        stringstream ss(line);
        string tok;
        while (getline(ss, tok, ',')) c.push_back(tok);
        if (c.size() < 6) continue;
        auto& e = g_data[Key(c[0], c[1], stoi(c[2]))];
        e.first.push_back(stod(c[4]));
        e.second.push_back(stod(c[5]));
    }
    return !g_data.empty();
}

static Series getSeries(const string& algo, const string& type, int metric) {
    Series s;
    for (auto& [k, v] : g_data) {
        if (get<0>(k) != algo || get<1>(k) != type) continue;
        const vector<double>& x = metric == 0 ? v.first : v.second;
        s.n.push_back(get<2>(k));  // map da sap theo n tang dan
        s.mean.push_back(accumulate(x.begin(), x.end(), 0.0) / x.size());
        s.lo.push_back(*min_element(x.begin(), x.end()));
        s.hi.push_back(*max_element(x.begin(), x.end()));
    }
    return s;
}

static double fitConst(const Series& s, const function<double(double)>& f, double nmin = 1000) {
    double sum = 0;
    int cnt = 0;
    for (size_t i = 0; i < s.n.size(); ++i)
        if (s.n[i] >= nmin) {
            sum += log(s.mean[i] / f(s.n[i]));
            ++cnt;
        }
    return cnt ? exp(sum / cnt) : 1.0;
}

static double slopeLogLog(const Series& s, double nmin = 1000) {
    double sx = 0, sy = 0, sxx = 0, sxy = 0;
    int m = 0;
    for (size_t i = 0; i < s.n.size(); ++i)
        if (s.n[i] >= nmin) {
            double x = log(s.n[i]), y = log(s.mean[i]);
            sx += x; sy += y; sxx += x * x; sxy += x * y;
            ++m;
        }
    return (m * sxy - sx * sy) / (m * sxx - sx * sx);
}

// ----------------------------------------------------------------- SVG
static string esc(const string& s) {
    string r;
    for (char c : s) {
        if (c == '&') r += "&amp;";
        else if (c == '<') r += "&lt;";
        else if (c == '>') r += "&gt;";
        else r += c;
    }
    return r;
}

static string num(double v) {
    char b[48];
    snprintf(b, sizeof b, "%.2f", v);
    return b;
}

struct Svg {
    ostringstream o;
    Svg(int w, int h) {
        o << "<svg xmlns=\"http://www.w3.org/2000/svg\" width=\"" << w << "\" height=\"" << h
          << "\" viewBox=\"0 0 " << w << " " << h
          << "\" font-family=\"DejaVu Sans, Arial, sans-serif\">\n"
          << "<rect width=\"100%\" height=\"100%\" fill=\"#ffffff\"/>\n";
    }
    void text(double x, double y, const string& s, int size, const char* col,
              const char* anchor = "start", double rot = 0) {
        o << "<text x=\"" << num(x) << "\" y=\"" << num(y) << "\" font-size=\"" << size
          << "\" fill=\"" << col << "\" text-anchor=\"" << anchor << "\"";
        if (rot != 0) o << " transform=\"rotate(" << rot << " " << num(x) << " " << num(y) << ")\"";
        o << ">" << esc(s) << "</text>\n";
    }
    void line(double x1, double y1, double x2, double y2, const char* col, double w,
              const char* dash = nullptr) {
        o << "<line x1=\"" << num(x1) << "\" y1=\"" << num(y1) << "\" x2=\"" << num(x2)
          << "\" y2=\"" << num(y2) << "\" stroke=\"" << col << "\" stroke-width=\"" << w << "\"";
        if (dash) o << " stroke-dasharray=\"" << dash << "\"";
        o << "/>\n";
    }
    void tick10(double x, double y, int k, const char* anchor) {  // nhan 10^k
        o << "<text x=\"" << num(x) << "\" y=\"" << num(y) << "\" font-size=\"11\" fill=\"" << INK2
          << "\" text-anchor=\"" << anchor << "\">10<tspan font-size=\"8\" dy=\"-5\">" << k
          << "</tspan></text>\n";
    }
};

struct Panel {
    double x0, y0, w, h;
    double lxmin, lxmax, lymin, lymax;  // log10
    double X(double n) const { return x0 + (log10(n) - lxmin) / (lxmax - lxmin) * w; }
    double Y(double v) const { return y0 + h - (log10(v) - lymin) / (lymax - lymin) * h; }
};

static void frame(Svg& s, const Panel& p, const string& title, const string& ylabel, bool showY) {
    for (int k = (int)p.lymin; k <= (int)p.lymax; ++k) {
        double y = p.Y(pow(10.0, k));
        s.line(p.x0, y, p.x0 + p.w, y, GRIDC, 1);
        if (showY) s.tick10(p.x0 - 6, y + 4, k, "end");
    }
    for (int k = (int)p.lxmin; k <= (int)p.lxmax; ++k) {
        double x = p.X(pow(10.0, k));
        s.line(x, p.y0, x, p.y0 + p.h, GRIDC, 1);
        s.tick10(x, p.y0 + p.h + 16, k, "middle");
    }
    s.line(p.x0, p.y0 + p.h, p.x0 + p.w, p.y0 + p.h, "#c2c2c2", 1.2);
    s.line(p.x0, p.y0, p.x0, p.y0 + p.h, "#c2c2c2", 1.2);
    s.text(p.x0 + p.w / 2, p.y0 + p.h + 38, "Kích thước đầu vào n (số điểm)", 12, INK2, "middle");
    if (showY) s.text(p.x0 - 52, p.y0 + p.h / 2, ylabel, 12, INK2, "middle", -90);
    s.text(p.x0, p.y0 - 12, title, 13, INK);
}

static void drawSeries(Svg& s, const Panel& p, const Series& d, const string& col, bool band) {
    if (d.n.empty()) return;
    if (band) {
        s.o << "<polygon fill=\"" << col << "\" fill-opacity=\"0.18\" points=\"";
        for (size_t i = 0; i < d.n.size(); ++i) s.o << num(p.X(d.n[i])) << "," << num(p.Y(d.hi[i])) << " ";
        for (size_t i = d.n.size(); i-- > 0;) s.o << num(p.X(d.n[i])) << "," << num(p.Y(d.lo[i])) << " ";
        s.o << "\"/>\n";
    }
    s.o << "<polyline fill=\"none\" stroke=\"" << col << "\" stroke-width=\"2\" points=\"";
    for (size_t i = 0; i < d.n.size(); ++i) s.o << num(p.X(d.n[i])) << "," << num(p.Y(d.mean[i])) << " ";
    s.o << "\"/>\n";
    for (size_t i = 0; i < d.n.size(); ++i)
        s.o << "<circle cx=\"" << num(p.X(d.n[i])) << "\" cy=\"" << num(p.Y(d.mean[i]))
            << "\" r=\"3.2\" fill=\"" << col << "\" stroke=\"#ffffff\" stroke-width=\"1\"/>\n";
}

static void drawTheory(Svg& s, const Panel& p, const function<double(double)>& f, double c) {
    s.o << "<polyline fill=\"none\" stroke=\"" << INK << "\" stroke-width=\"1.4\" stroke-dasharray=\"6 4\" points=\"";
    const int K = 80;
    for (int i = 0; i <= K; ++i) {
        double lx = p.lxmin + (p.lxmax - p.lxmin) * i / K;
        double n = pow(10.0, lx);
        double v = c * f(n);
        if (v <= 0) continue;
        double y = p.Y(v);
        if (y < p.y0 || y > p.y0 + p.h) continue;  // chi ve phan nam trong khung
        s.o << num(p.X(n)) << "," << num(y) << " ";
    }
    s.o << "\"/>\n";
}

struct LegendItem {
    string col, label;
    bool dashed;
};

static void legend(Svg& s, const Panel& p, const vector<LegendItem>& items) {
    double y = p.y0 + 16;
    for (auto& it : items) {
        s.line(p.x0 + 10, y - 4, p.x0 + 32, y - 4, it.col.c_str(), it.dashed ? 1.4 : 2.2,
               it.dashed ? "6 4" : nullptr);
        s.text(p.x0 + 38, y, it.label, 11, INK2);
        y += 17;
    }
}

static void yRange(const vector<const Series*>& ss, const vector<double>& extra, double& lo, double& hi) {
    double mn = 1e300, mx = -1e300;
    for (auto* s : ss)
        for (size_t i = 0; i < s->n.size(); ++i) {
            mn = min(mn, s->lo[i]);
            mx = max(mx, s->hi[i]);
        }
    for (double v : extra) { mn = min(mn, v); mx = max(mx, v); }
    lo = floor(log10(max(mn, 1e-12)));
    hi = ceil(log10(mx));
    if (hi <= lo) hi = lo + 1;
}

static void xRange(const vector<const Series*>& ss, double& lo, double& hi) {
    double mn = 1e300, mx = 0;
    for (auto* s : ss) {
        if (s->n.empty()) continue;
        mn = min(mn, s->n.front());
        mx = max(mx, s->n.back());
    }
    lo = floor(log10(mn));
    hi = ceil(log10(mx));
}

// ----------------------------------------------------- do thi tung giai thuat
static void perAlgo(const string& algo, const string& dir, vector<string>& fits) {
    const int W = 1100, H = 480;
    Svg s(W, H);
    s.text(20, 28, ALGO_NAME[algo] + " — độ phức tạp lý thuyết O(" + THEORY[algo].second + ")", 16, INK);
    for (int metric = 0; metric < 2; ++metric) {
        string ylabel = metric == 0 ? "Thời gian thực thi (ms)" : "Số phép toán cơ bản";
        string ttl = metric == 0 ? "Thời gian thực thi" : "Số phép toán cơ bản";
        vector<Series> ser;
        for (auto& t : TYPES) ser.push_back(getSeries(algo, t, metric));
        double c = fitConst(ser[0], THEORY[algo].first);
        vector<const Series*> ptr;
        for (auto& x : ser) ptr.push_back(&x);
        Panel p;
        p.x0 = 95 + metric * 540; p.y0 = 80; p.w = 430; p.h = 330;
        xRange(ptr, p.lxmin, p.lxmax);
        double nmin = ser[0].n.front(), nmax = ser[0].n.back();
        yRange(ptr, {c * THEORY[algo].first(nmin), c * THEORY[algo].first(nmax)}, p.lymin, p.lymax);
        frame(s, p, ttl, ylabel, true);
        for (size_t i = 0; i < TYPES.size(); ++i) drawSeries(s, p, ser[i], TYPE_COL[TYPES[i]], true);
        drawTheory(s, p, THEORY[algo].first, c);
        vector<LegendItem> lg;
        for (auto& t : TYPES) lg.push_back({TYPE_COL[t], TYPE_NAME[t], false});
        char b[96];
        snprintf(b, sizeof b, "Lý thuyết c·%s  (c = %.3g)", THEORY[algo].second.c_str(), c);
        lg.push_back({INK, b, true});
        legend(s, p, lg);
        char fb[256];
        snprintf(fb, sizeof fb, "%-6s %-22s hệ số mũ thực nghiệm (random, n>=1000) = %.2f   c = %.4g",
                 algo.c_str(), ttl.c_str(), slopeLogLog(ser[0]), c);
        fits.push_back(fb);
    }
    s.text(20, H - 12, "Đường liền: trung bình 5 bộ dữ liệu; vùng tô: min–max; đường nét đứt: lý thuyết đã nhân hằng số. Trục log-log.", 11, INK2);
    s.o << "</svg>\n";
    ofstream(dir + "/" + algo + ".svg") << s.o.str();
}

// ------------------------------------------------------- do thi so sanh chung
static void compare(int metric, const string& fname, const string& dir) {
    const int W = 1500, H = 480;
    Svg s(W, H);
    string ylabel = metric == 0 ? "Thời gian thực thi (ms)" : "Số phép toán cơ bản";
    s.text(20, 28, "So sánh 3 giải thuật — " + ylabel, 16, INK);
    vector<vector<Series>> ser(TYPES.size());
    vector<const Series*> all;
    for (size_t t = 0; t < TYPES.size(); ++t)
        for (auto& a : ALGOS) ser[t].push_back(getSeries(a, TYPES[t], metric));
    for (auto& v : ser)
        for (auto& x : v) all.push_back(&x);
    double lxmin, lxmax, lymin, lymax;
    xRange(all, lxmin, lxmax);
    yRange(all, {}, lymin, lymax);
    for (size_t t = 0; t < TYPES.size(); ++t) {
        Panel p;
        p.x0 = 90 + t * 470; p.y0 = 80; p.w = 380; p.h = 330;
        p.lxmin = lxmin; p.lxmax = lxmax; p.lymin = lymin; p.lymax = lymax;
        frame(s, p, TYPE_NAME[TYPES[t]], ylabel, t == 0);
        for (size_t a = 0; a < ALGOS.size(); ++a) drawSeries(s, p, ser[t][a], ALGO_COL[ALGOS[a]], false);
        if (t == 0) {
            vector<LegendItem> lg;
            for (auto& a : ALGOS) lg.push_back({ALGO_COL[a], ALGO_NAME[a], false});
            legend(s, p, lg);
        }
    }
    s.o << "</svg>\n";
    ofstream(dir + "/" + fname) << s.o.str();
}

int main(int argc, char** argv) {
    if (argc < 3) {
        fprintf(stderr, "Dung: %s <raw.csv> <thu_muc_dau_ra>\n", argv[0]);
        return 1;
    }
    string dir = argv[2];
    if (!loadCsv(argv[1])) {
        fprintf(stderr, "Khong doc duoc %s\n", argv[1]);
        return 1;
    }
    fs::create_directories(dir);
    vector<string> fits;
    for (auto& a : ALGOS) perAlgo(a, dir, fits);
    compare(0, "compare_time.svg", dir);
    compare(1, "compare_ops.svg", dir);

    ofstream sm(dir + "/summary.csv");
    sm << "algorithm,type,n,runs,time_ms_mean,time_ms_min,time_ms_max,ops_mean\n";
    for (auto& a : ALGOS)
        for (auto& t : TYPES) {
            Series ts = getSeries(a, t, 0), os = getSeries(a, t, 1);
            for (size_t i = 0; i < ts.n.size(); ++i) {
                char b[256];
                snprintf(b, sizeof b, "%s,%s,%d,%zu,%.6f,%.6f,%.6f,%.0f\n", a.c_str(), t.c_str(),
                         (int)ts.n[i], g_data[Key(a, t, (int)ts.n[i])].first.size(), ts.mean[i],
                         ts.lo[i], ts.hi[i], os.mean[i]);
                sm << b;
            }
        }
    ofstream ft(dir + "/fit.txt");
    for (auto& l : fits) {
        ft << l << "\n";
        puts(l.c_str());
    }
    printf("Da ghi do thi (SVG) vao %s\n", dir.c_str());
    return 0;
}

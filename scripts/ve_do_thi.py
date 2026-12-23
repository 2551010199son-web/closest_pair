#!/usr/bin/env python3
"""Ve do thi do phuc tap tu tep so lieu tho (CSV) do chuong trinh C++ ghi ra.

Dung:   python ve_do_thi.py [tep_csv] [thu_muc_dau_ra]
Mac dinh: python ve_do_thi.py results/raw.csv charts

Tep CSV can cac cot: algorithm,type,n,seed,time_ms,ops,d2
  algorithm : brute | dc | dcopt
  type      : random | line | grid
(cung dinh dang voi results/raw.csv cua 'make bench' va tep ketqua.csv cua
 chay_do_thoi_gian.cpp)

Dau ra (PNG, dpi 200) trong thu muc dau ra:
  brute.png, dc.png, dcopt.png   moi giai thuat 1 do thi (thoi gian + so phep toan),
                                 co duong ly thuyet c*f(n) da nhan hang so
  compare_time.png               so sanh chung 3 giai thuat ve thoi gian
  compare_ops.png                so sanh chung 3 giai thuat ve so phep toan
  fit.txt                        he so mu thuc nghiem va hang so c

Duong ly thuyet: brute ~ n^2, dc ~ n*log2(n)^2, dcopt ~ n*log2(n).
Hang so c = trung binh nhan cua y/f(n) tren du lieu 'random' voi n >= 1000.
Thang log-log. Duong lien = trung binh cac bo (seed); vung to = min-max.
Can: pip install pandas numpy matplotlib
"""
import os
import sys

import matplotlib

matplotlib.use("Agg")  # khong can man hinh, chi ghi file
import matplotlib.pyplot as plt  # noqa: E402
import numpy as np  # noqa: E402
import pandas as pd  # noqa: E402

# ------------------------------------------------------------------ cau hinh
ALGOS = ["brute", "dc", "dcopt"]
TYPES = ["random", "line", "grid"]

ALGO_NAME = {
    "brute": "Vét cạn",
    "dc": "Chia để trị (sắp xếp lại mỗi bước)",
    "dcopt": "Chia để trị tối ưu (trộn theo y)",
}
TYPE_NAME = {
    "random": "Ngẫu nhiên (trung bình)",
    "line": "Đường thẳng (xấu nhất)",
    "grid": "Lưới đều (tốt nhất)",
}
THEORY = {
    "brute": (lambda n: n ** 2, "n²"),
    "dc": (lambda n: n * np.log2(n) ** 2, "n·log²n"),
    "dcopt": (lambda n: n * np.log2(n), "n·log n"),
}
TYPE_COL = {"random": "#257de0", "line": "#f47230", "grid": "#00b894"}
ALGO_COL = {"brute": "#257de0", "dc": "#f47230", "dcopt": "#00b894"}
# FIG_SCALE < 1 thu nho khung ve (chu to hon tuong doi) - dung khi chen vao bao cao
KSCALE = float(os.environ.get("FIG_SCALE", "1"))
INK, INK2, GRID = "#191919", "#666666", "#e7e7e7"
METRICS = [("time_ms", "Thời gian thực thi (ms)"), ("ops", "Số phép toán cơ bản")]

plt.rcParams.update({
    "font.family": "DejaVu Sans",
    "axes.edgecolor": "#c2c2c2",
    "axes.labelcolor": INK2,
    "xtick.color": INK2,
    "ytick.color": INK2,
    "axes.grid": True,
    "grid.color": GRID,
    "grid.linewidth": 0.8,
    "axes.spines.top": False,
    "axes.spines.right": False,
})


# ------------------------------------------------------------------ du lieu
def doc_du_lieu(path):
    if not os.path.exists(path):
        print(f"Khong tim thay tep {path}!")
        sys.exit(1)
    df = pd.read_csv(path)
    can = ["algorithm", "type", "n", "time_ms", "ops"]
    for c in can:
        if c not in df.columns:
            raise ValueError(f"Thieu cot du lieu: {c}")
    for c in ["n", "time_ms", "ops"]:
        df[c] = pd.to_numeric(df[c], errors="coerce")
    df = df.dropna(subset=["n", "time_ms", "ops"])
    df = df[(df["n"] > 0) & (df["time_ms"] > 0) & (df["ops"] > 0)]
    return df


def chuoi(df, algo, typ, col):
    """Tra ve (n, trung binh, min, max) theo n cho mot (giai thuat, loai du lieu)."""
    d = df[(df["algorithm"] == algo) & (df["type"] == typ)]
    g = d.groupby("n")[col].agg(["mean", "min", "max"]).reset_index().sort_values("n")
    return g["n"].to_numpy(float), g["mean"].to_numpy(), g["min"].to_numpy(), g["max"].to_numpy()


def hang_so(n, y, f, nmin=1000):
    m = n >= nmin
    return float(np.exp(np.mean(np.log(y[m] / f(n[m])))))


def he_so_mu(n, y, nmin=1000):
    m = n >= nmin
    return float(np.polyfit(np.log(n[m]), np.log(y[m]), 1)[0])


def dinh_dang(ax, ylabel, title):
    ax.set_xscale("log")
    ax.set_yscale("log")
    ax.set_xlabel("Kích thước đầu vào n (số điểm)")
    ax.set_ylabel(ylabel)
    ax.set_title(title, fontsize=10, color=INK, loc="left")


# ------------------------------------------------------------------ ve
def ve_tung_giai_thuat(df, algo, outdir, fits):
    f, nhan = THEORY[algo]
    fig, axes = plt.subplots(1, 2, figsize=(11 * KSCALE, 4.6 * KSCALE))
    for ax, (col, ylabel) in zip(axes, METRICS):
        n_r, y_r, _, _ = chuoi(df, algo, "random", col)
        c = hang_so(n_r, y_r, f)
        for typ in TYPES:
            n, mean, lo, hi = chuoi(df, algo, typ, col)
            if len(n) == 0:
                continue
            ax.fill_between(n, lo, hi, color=TYPE_COL[typ], alpha=0.18, lw=0)
            ax.plot(n, mean, "-o", color=TYPE_COL[typ], ms=4.5, lw=1.8,
                    markeredgecolor="white", markeredgewidth=0.8, label=TYPE_NAME[typ])
        nn = np.logspace(np.log10(n_r.min()), np.log10(n_r.max()), 100)
        ax.plot(nn, c * f(nn), "--", color=INK, lw=1.4,
                label=f"Lý thuyết c·{nhan}  (c = {c:.3g})")
        dinh_dang(ax, ylabel, ylabel.split(" (")[0])
        ax.legend(fontsize=8, frameon=False, loc="upper center", bbox_to_anchor=(0.5, -0.3), ncol=2)
        fits.append(f"{algo:6s} {ylabel:26s} hệ số mũ thực nghiệm (random, n>=1000) = "
                    f"{he_so_mu(n_r, y_r):.2f}   c = {c:.4g}")
    fig.suptitle(f"{ALGO_NAME[algo]} — độ phức tạp lý thuyết O({nhan})",
                 fontsize=12, x=0.01, ha="left")
    fig.text(0.01, 0.005, "Đường liền: trung bình các bộ dữ liệu; vùng tô: min–max; "
             "nét đứt: lý thuyết đã nhân hằng số. Trục log-log.", fontsize=7.5, color=INK2)
    fig.tight_layout(rect=(0, 0.03, 1, 0.94))
    fig.savefig(os.path.join(outdir, f"{algo}.png"), dpi=200, bbox_inches="tight")
    plt.close(fig)


def ve_so_sanh(df, col, ylabel, fname, outdir):
    fig, axes = plt.subplots(1, 3, figsize=(14 * KSCALE, 4.6 * KSCALE), sharey=True)
    for ax, typ in zip(axes, TYPES):
        for algo in ALGOS:
            n, mean, _, _ = chuoi(df, algo, typ, col)
            if len(n) == 0:
                continue
            ax.plot(n, mean, "-o", color=ALGO_COL[algo], ms=4.5, lw=1.8,
                    markeredgecolor="white", markeredgewidth=0.8, label=ALGO_NAME[algo])
        dinh_dang(ax, ylabel, TYPE_NAME[typ])
    axes[0].legend(fontsize=8, frameon=False, loc="upper left")
    for ax in axes[1:]:
        ax.set_ylabel("")
    fig.suptitle(f"So sánh 3 giải thuật — {ylabel}", fontsize=12, x=0.01, ha="left")
    fig.tight_layout(rect=(0, 0, 1, 0.94))
    fig.savefig(os.path.join(outdir, fname), dpi=200)
    plt.close(fig)


def main():
    csv_path = sys.argv[1] if len(sys.argv) > 1 else "results/raw.csv"
    outdir = sys.argv[2] if len(sys.argv) > 2 else "charts"
    os.makedirs(outdir, exist_ok=True)
    df = doc_du_lieu(csv_path)

    fits = []
    for algo in ALGOS:
        ve_tung_giai_thuat(df, algo, outdir, fits)
    ve_so_sanh(df, "time_ms", "Thời gian thực thi (ms)", "compare_time.png", outdir)
    ve_so_sanh(df, "ops", "Số phép toán cơ bản", "compare_ops.png", outdir)

    with open(os.path.join(outdir, "fit.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(fits) + "\n")
    print("\n".join(fits))
    print(f"\nHOAN TAT VE DO THI! Da luu vao thu muc: {outdir}")


if __name__ == "__main__":
    main()

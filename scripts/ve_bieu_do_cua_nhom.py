"""Ve bieu do - GIU NGUYEN script goc cua nhom (ve_bieu_do.py), chi bo sung them phan danh dau
'# [BO SUNG]' de dap ung de bai:
  - doc duoc CA tep dang ngang (results.csv: type,n,trial,brute_ms,dc_nlog2n_ms,dc_nlogn_ms)
    LAN tep dang dai do chuong trinh C++ ghi ra (results/raw.csv: algorithm,type,n,seed,time_ms,ops,d2)
  - ve them do thi RIENG tung giai thuat, co duong ly thuyet c*f(n)
  - ve them do thi so phep toan (neu tep co cot ops)
Chay:  py ve_bieu_do_cua_nhom.py results/raw.csv          (hoac  py ve_bieu_do_cua_nhom.py results.csv)
"""
import os
import sys

import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

# ==========================================
# 1. DOC DU LIEU
# ==========================================

file_name = sys.argv[1] if len(sys.argv) > 1 else "results.csv"  # [BO SUNG] nhan ten tep tu dong lenh

if not os.path.exists(file_name):
    print(f"Khong tim thay file {file_name}!")
    sys.exit(1)

df = pd.read_csv(file_name)

# [BO SUNG] Neu la tep dang dai (raw.csv) thi doi sang dang ngang cua script goc
ops_columns = []
if "algorithm" in df.columns:
    amap = {"brute": "brute", "dc": "dc_nlog2n", "dcopt": "dc_nlogn"}
    df["alg"] = df["algorithm"].map(amap)
    wide = df.pivot_table(index=["type", "n", "seed"], columns="alg", values=["time_ms", "ops"]).reset_index()
    wide.columns = ["_".join(c).strip("_") if c[1] else c[0] for c in wide.columns]
    wide = wide.rename(columns={"seed": "trial"})
    for a in amap.values():
        wide = wide.rename(columns={f"time_ms_{a}": f"{a}_ms", f"ops_{a}": f"{a}_ops"})
    df = wide
    ops_columns = ["brute_ops", "dc_nlog2n_ops", "dc_nlogn_ops"]

# Kiem tra cac cot bat buoc
required_columns = [
    "type",
    "n",
    "trial",
    "brute_ms",
    "dc_nlog2n_ms",
    "dc_nlogn_ms"
]

for col in required_columns:
    if col not in df.columns:
        raise ValueError(f"Thieu cot du lieu: {col}")

# Chuyen cac cot thoi gian sang dang so
time_columns = [
    "brute_ms",
    "dc_nlog2n_ms",
    "dc_nlogn_ms"
]

for col in time_columns + ops_columns:
    df[col] = pd.to_numeric(df[col], errors="coerce")

# ==========================================
# 2. TINH THOI GIAN TRUNG BINH
# ==========================================

average = (
    df.groupby(["type", "n"], as_index=False)[time_columns + ops_columns]
    .mean()
)

# Thu tu cac loai du lieu
data_types = ["random", "line", "grid"]

# Ten hien thi tren bieu do
type_names = {
    "random": "Random Data",
    "line": "Line Data",
    "grid": "Grid Data"
}

# Ten cac thuat toan
algorithms = {
    "brute_ms": "Brute Force O(n^2)",
    "dc_nlog2n_ms": "Divide & Conquer O(n log^2 n)",
    "dc_nlogn_ms": "Optimized D&C O(n log n)"
}

# ==========================================
# 3. TAO THU MUC LUU BIEU DO
# ==========================================

os.makedirs("charts", exist_ok=True)

# ==========================================
# 4. VE BIEU DO RIENG CHO TUNG LOAI
# ==========================================

for data_type in data_types:

    data = average[average["type"] == data_type].copy()

    if data.empty:
        print(f"Khong co du lieu: {data_type}")
        continue

    data = data.sort_values("n")

    plt.figure(figsize=(10, 6))

    for column, label in algorithms.items():

        # Bo qua cac gia tri thoi gian khong hop le (NaN hoac <= 0)
        valid = data[
            (data["n"] > 0) &
            (data[column] > 0)
        ]

        if valid.empty:
            continue

        plt.plot(
            valid["n"],
            valid[column],
            marker="o",
            linewidth=2,
            markersize=6,
            label=label
        )

    plt.xscale("log")
    plt.yscale("log")

    plt.title(
        f"Closest Pair - {type_names[data_type]}",
        fontsize=15
    )

    plt.xlabel("Number of points n", fontsize=12)
    plt.ylabel("Execution time (ms)", fontsize=12)

    plt.grid(True, which="both", linestyle="--", alpha=0.5)

    plt.legend()
    plt.tight_layout()

    output_file = f"charts/{data_type}_chart.png"

    plt.savefig(output_file, dpi=300)

    # Dong hinh de giai phong bo nho (khong dung plt.show() vi no dung chuong trinh lai)
    plt.close()

    print(f"Da luu: {output_file}")

# ==========================================
# 5. [BO SUNG] DO THI RIENG TUNG GIAI THUAT + DUONG LY THUYET
# ==========================================
# De bai: moi giai thuat 1 do thi, co duong ly thuyet c*f(n) (c = hang so nhan).
# c lay bang trung binh nhan cua y/f(n) tren du lieu random, n >= 1000.

theory = {
    "brute": ("brute", "Brute Force", lambda n: n ** 2, "c * n^2"),
    "dc_nlog2n": ("dc_nlog2n", "Divide & Conquer", lambda n: n * np.log2(n) ** 2, "c * n log^2 n"),
    "dc_nlogn": ("dc_nlogn", "Optimized D&C", lambda n: n * np.log2(n), "c * n log n"),
}
metrics = [("ms", "Execution time (ms)", "time")]
if ops_columns:
    metrics.append(("ops", "Basic operations", "ops"))

for key, (prefix, title, f, f_label) in theory.items():
    for suffix, ylabel, tag in metrics:
        col = f"{prefix}_{suffix}"
        base = average[(average["type"] == "random") & (average["n"] >= 1000) & (average[col] > 0)]
        if base.empty:
            continue
        c = float(np.exp(np.mean(np.log(base[col] / f(base["n"].astype(float))))))

        plt.figure(figsize=(10, 6))
        for data_type in data_types:
            d = average[(average["type"] == data_type) & (average[col] > 0)].sort_values("n")
            if d.empty:
                continue
            plt.plot(d["n"], d[col], marker="o", linewidth=2, markersize=6, label=type_names[data_type])
        nn = np.logspace(np.log10(base["n"].min()), np.log10(average["n"].max()), 100)
        plt.plot(nn, c * f(nn), "k--", linewidth=1.5, label=f"Theory: {f_label} (c = {c:.3g})")

        plt.xscale("log")
        plt.yscale("log")
        plt.title(f"{title} - {ylabel}", fontsize=15)
        plt.xlabel("Number of points n", fontsize=12)
        plt.ylabel(ylabel, fontsize=12)
        plt.grid(True, which="both", linestyle="--", alpha=0.5)
        plt.legend()
        plt.tight_layout()
        output_file = f"charts/{key}_{tag}.png"
        plt.savefig(output_file, dpi=300)
        plt.close()
        print(f"Da luu: {output_file}")

print("\nHOAN TAT VE BIEU DO!")

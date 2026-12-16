import csv
import math
import os
from collections import defaultdict
import matplotlib.pyplot as plt


def doc_du_lieu(csv_path="raw_results.csv"):
    """Đọc tệp số liệu thô raw_results.csv, gom theo [nhóm][thuật toán][n]."""
    if not os.path.exists(csv_path):
        raise FileNotFoundError(
            f"Không tìm thấy '{csv_path}'. Hãy chạy chương trình C++ (chế độ 1) trước để tạo dữ liệu."
        )

    thoi_gian = defaultdict(lambda: defaultdict(lambda: defaultdict(list)))
    phep_toan = defaultdict(lambda: defaultdict(lambda: defaultdict(list)))
    gia_tri_S = defaultdict(dict)

    with open(csv_path, mode="r", encoding="utf-8-sig", newline="") as f:
        reader = csv.DictReader(f)
        for row in reader:
            nhom = row["Nhom"].strip()
            tt = row["ThuatToan"].strip()
            n = int(row["n"])
            S = float(row["S"])
            ms = float(row["ThoiGian_ms"])
            ops = float(row["SoPhepToan"])
            gia_tri_S[nhom][n] = S
            if ms >= 0:
                thoi_gian[nhom][tt][n].append(ms)
            if ops >= 0:
                phep_toan[nhom][tt][n].append(ops)

    return thoi_gian, phep_toan, gia_tri_S


def tinh_hang_so_ly_thuyet(ns, means, f_ly_thuyet, nguong_min=0.5):
    """Khớp hằng số c bằng trung bình hình học của (giá trị thực nghiệm / f(n))."""
    logs = []
    for n, y in zip(ns, means):
        if y >= nguong_min:
            logs.append(math.log(y / f_ly_thuyet(n)))
    if not logs:
        logs = [math.log(max(y, 1e-6) / f_ly_thuyet(n)) for n, y in zip(ns, means)]
    return math.exp(sum(logs) / len(logs))


def ve_bieu_do_don(du_lieu_tt, ten_tt, mau, f_ly_thuyet, nhan_ly_thuyet,
                   tieu_de, nhan_y, ten_file_base, nguong_khop=0.5):
    """Vẽ biểu đồ riêng cho 1 giải thuật kèm chấm từng lần đo, đường trung bình và đường lý thuyết."""
    ns = sorted(du_lieu_tt.keys())
    means = [sum(du_lieu_tt[n]) / len(du_lieu_tt[n]) for n in ns]

    fig, ax = plt.subplots(figsize=(8.2, 5.0))

    # 1) Chấm nhỏ cho từng lần chạy độc lập (r1..r5)
    x_raw, y_raw = [], []
    for n in ns:
        for val in du_lieu_tt[n]:
            x_raw.append(n)
            y_raw.append(max(val, 1e-4))
    ax.scatter(x_raw, y_raw, color=mau, alpha=0.35, s=22, zorder=2, label="Từng lần đo (r1..r5)")

    # 2) Đường trung bình thực nghiệm
    y_mean_plot = [max(m, 1e-4) for m in means]
    ax.plot(ns, y_mean_plot, color=mau, marker="o", linewidth=2.2, markersize=5.2,
            zorder=4, label=f"Thực nghiệm {ten_tt} (trung bình 5 lần)")

    # 3) Đường lý thuyết c * f(n)
    c = tinh_hang_so_ly_thuyet(ns, means, f_ly_thuyet, nguong_min=nguong_khop)
    y_theory = [c * f_ly_thuyet(n) for n in ns]
    ax.plot(ns, y_theory, color="#444444", linestyle="--", linewidth=1.8,
            zorder=3, label=f"{nhan_ly_thuyet} (c = {c:.2e})")

    ax.set_yscale("log")
    ymin_emp = min(y_raw)
    ymax_emp = max(y_raw)
    ax.set_ylim(10 ** math.floor(math.log10(ymin_emp)), 10 ** math.ceil(math.log10(ymax_emp * 1.6)))

    ax.set_xticks(ns)
    if len(ns) > 12:
        ax.tick_params(axis="x", rotation=30)
    ax.set_xlabel("Kích thước tập đầu vào n (số phần tử)", fontsize=11)
    ax.set_ylabel(nhan_y, fontsize=11)
    ax.set_title(tieu_de, fontsize=12.2, fontweight="bold", pad=12)
    ax.grid(True, which="major", linestyle="-", alpha=0.35)
    ax.grid(True, which="minor", linestyle=":", alpha=0.2)
    ax.legend(loc="upper left", fontsize=9.5, framealpha=0.92)

    plt.tight_layout()
    fig.savefig(f"charts/{ten_file_base}.png", dpi=300)
    fig.savefig(f"charts/{ten_file_base}.pdf")
    plt.close(fig)


def ve_bieu_do_so_sanh(du_lieu_nhom, cau_hinh_tt, tieu_de, nhan_y, ten_file_base):
    """Vẽ biểu đồ so sánh chung các giải thuật trên cùng một tập dữ liệu."""
    fig, ax = plt.subplots(figsize=(8.4, 5.2))
    all_ns = set()

    for key, ten_hien_thi, mau, marker in cau_hinh_tt:
        if key not in du_lieu_nhom:
            continue
        ns = sorted(du_lieu_nhom[key].keys())
        all_ns.update(ns)
        means = [max(sum(du_lieu_nhom[key][n]) / len(du_lieu_nhom[key][n]), 1e-4) for n in ns]
        ax.plot(ns, means, color=mau, marker=marker, linewidth=2.2, markersize=5.5,
                label=ten_hien_thi)

    ax.set_yscale("log")
    ns_sorted = sorted(all_ns)
    ax.set_xticks(ns_sorted)
    if len(ns_sorted) > 12:
        ax.tick_params(axis="x", rotation=30)
    ax.set_xlabel("Kích thước tập đầu vào n (số phần tử)", fontsize=11)
    ax.set_ylabel(nhan_y, fontsize=11)
    ax.set_title(tieu_de, fontsize=12.2, fontweight="bold", pad=12)
    ax.grid(True, which="major", linestyle="-", alpha=0.35)
    ax.grid(True, which="minor", linestyle=":", alpha=0.2)
    ax.legend(loc="upper left", fontsize=9.5, framealpha=0.92)

    plt.tight_layout()
    fig.savefig(f"charts/{ten_file_base}.png", dpi=300)
    fig.savefig(f"charts/{ten_file_base}.pdf")
    plt.close(fig)


def main():
    thoi_gian, phep_toan, gia_tri_S = doc_du_lieu("raw_results.csv")
    os.makedirs("charts", exist_ok=True)

    # Hàm độ phức tạp lý thuyết cho từng giải thuật
    f_backtrack = lambda n: float(2 ** n)
    f_bitset = lambda n: float(n) * (gia_tri_S["group1"].get(n, 20001.0) / 64.0)
    f_mitm = lambda n: float(max(1, n // 2)) * (2.0 ** (n / 2.0))

    cau_hinh_g1 = [
        ("Backtracking", "Quay lui nhánh cận (dừng ở n = 32)", "#c0392b", "s"),
        ("MITM", "Meet-in-the-Middle (dừng ở n = 40)", "#2471a3", "^"),
        ("Bitset_DP", "Quy hoạch động Bitset (đến n = 220)", "#1e8449", "o"),
    ]
    cau_hinh_g2 = [
        ("Backtracking", "Quay lui nhánh cận (dừng ở n = 32)", "#c0392b", "s"),
        ("MITM", "Meet-in-the-Middle (đến n = 40)", "#2471a3", "^"),
    ]

    # 1. Nhóm đồ thị Thời gian thực thi (ms)
    ve_bieu_do_don(
        thoi_gian["group2"]["Backtracking"], "Quay lui nhánh cận", "#c0392b",
        f_backtrack, "Lý thuyết: c * 2^n",
        "Quay lui nhánh cận (S lớn): Thời gian thực thi theo n",
        "Thời gian thực thi trung bình (ms, thang log)",
        "backtracking_time", nguong_khop=0.5
    )
    ve_bieu_do_don(
        thoi_gian["group1"]["Bitset_DP"], "Quy hoạch động Bitset", "#1e8449",
        f_bitset, "Lý thuyết: c * (n * S / 64)",
        "Quy hoạch động Bitset (S = 20001): Thời gian thực thi theo n",
        "Thời gian thực thi trung bình (ms, thang log)",
        "bitset_time", nguong_khop=0.05
    )
    ve_bieu_do_don(
        thoi_gian["group2"]["MITM"], "Meet-in-the-Middle", "#2471a3",
        f_mitm, "Lý thuyết: c * (n/2) * 2^(n/2)",
        "Meet-in-the-Middle (S lớn): Thời gian thực thi theo n",
        "Thời gian thực thi trung bình (ms, thang log)",
        "mitm_time", nguong_khop=0.5
    )
    ve_bieu_do_so_sanh(
        thoi_gian["group1"], cau_hinh_g1,
        "So sánh thời gian thực thi 3 giải thuật (Nhóm 1: S nhỏ = 20001)",
        "Thời gian thực thi trung bình (ms, thang log)",
        "sosanh_time"
    )
    ve_bieu_do_so_sanh(
        thoi_gian["group2"], cau_hinh_g2,
        "So sánh thời gian thực thi khi S rất lớn ~ 10^12 (Nhóm 2)",
        "Thời gian thực thi trung bình (ms, thang log)",
        "sosanh_Slon_time"
    )

    # 2. Nhóm đồ thị Số phép toán cơ bản
    ve_bieu_do_don(
        phep_toan["group2"]["Backtracking"], "Quay lui nhánh cận", "#c0392b",
        f_backtrack, "Lý thuyết: c * 2^n",
        "Quay lui nhánh cận (S lớn): Số phép toán cơ bản theo n",
        "Số phép toán cơ bản trung bình (thang log)",
        "backtracking_ops", nguong_khop=1000
    )
    ve_bieu_do_don(
        phep_toan["group1"]["Bitset_DP"], "Quy hoạch động Bitset", "#1e8449",
        f_bitset, "Lý thuyết: c * (n * S / 64)",
        "Quy hoạch động Bitset (S = 20001): Số phép toán cơ bản theo n",
        "Số phép toán cơ bản trung bình (thang log)",
        "bitset_ops", nguong_khop=1000
    )
    ve_bieu_do_don(
        phep_toan["group2"]["MITM"], "Meet-in-the-Middle", "#2471a3",
        f_mitm, "Lý thuyết: c * (n/2) * 2^(n/2)",
        "Meet-in-the-Middle (S lớn): Số phép toán cơ bản theo n",
        "Số phép toán cơ bản trung bình (thang log)",
        "mitm_ops", nguong_khop=1000
    )
    ve_bieu_do_so_sanh(
        phep_toan["group1"], cau_hinh_g1,
        "So sánh số phép toán cơ bản 3 giải thuật (Nhóm 1: S nhỏ = 20001)",
        "Số phép toán cơ bản trung bình (thang log)",
        "sosanh_ops"
    )
    ve_bieu_do_so_sanh(
        phep_toan["group2"], cau_hinh_g2,
        "So sánh số phép toán cơ bản khi S rất lớn ~ 10^12 (Nhóm 2)",
        "Số phép toán cơ bản trung bình (thang log)",
        "sosanh_Slon_ops"
    )

    print("Da xuat 10 bieu do (20 tep .png va .pdf) vao thu muc charts/!")


if __name__ == "__main__":
    main()
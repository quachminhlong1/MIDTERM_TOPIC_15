import csv
import math
import os
from collections import defaultdict
import matplotlib.pyplot as plt
from matplotlib.ticker import ScalarFormatter


def doc_du_lieu(csv_path="raw_results.csv"):
    """Đọc tệp số liệu thô raw_results.csv, gom theo [thuật toán][n]."""
    if not os.path.exists(csv_path):
        raise FileNotFoundError(
            f"Không tìm thấy '{csv_path}'. Hãy chạy chương trình C++ (chế độ 1) trước để tạo dữ liệu."
        )

    thoi_gian = defaultdict(lambda: defaultdict(list))
    phep_toan = defaultdict(lambda: defaultdict(list))

    with open(csv_path, mode="r", encoding="utf-8-sig", newline="") as f:
        reader = csv.DictReader(f)
        for row in reader:
            tt = row["ThuatToan"].strip()
            n = int(row["n"])
            ms = float(row["ThoiGian_ms"])
            ops = float(row["SoPhepToan"])
            if ms >= 0:
                thoi_gian[tt][n].append(ms)
            if ops >= 0:
                phep_toan[tt][n].append(ops)

    return thoi_gian, phep_toan


def tinh_hang_so_ly_thuyet(ns, means, f_ly_thuyet, nguong_min=0.5):
    """Khớp hằng số c bằng trung bình hình học của (giá trị thực nghiệm / f(n))."""
    logs = []
    for n, y in zip(ns, means):
        if y >= nguong_min:
            logs.append(math.log(y / f_ly_thuyet(n)))
    if not logs:
        logs = [math.log(max(y, 1e-6) / f_ly_thuyet(n)) for n, y in zip(ns, means)]
    return math.exp(sum(logs) / len(logs))


def cau_hinh_truc_x_log(ax, ticks):
    """Đặt trục hoành thang logarit với các nhãn số nguyên dễ đọc khi n trải từ 4 đến 1000."""
    ax.set_xscale("log")
    ax.set_xticks(ticks)
    fmt = ScalarFormatter()
    fmt.set_scientific(False)
    ax.xaxis.set_major_formatter(fmt)
    ax.tick_params(axis="x", which="minor", bottom=False)


def ve_bieu_do_don(du_lieu_tt, ten_tt, mau, f_ly_thuyet, nhan_ly_thuyet,
                   tieu_de, nhan_y, ten_file_base, x_ticks, x_log=False, nguong_khop=0.5):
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
    ax.scatter(x_raw, y_raw, color=mau, alpha=0.35, s=20, zorder=2, label="Từng lần đo (r1..r5)")

    # 2) Đường trung bình thực nghiệm
    y_mean_plot = [max(m, 1e-4) for m in means]
    ax.plot(ns, y_mean_plot, color=mau, marker="o", linewidth=2.0, markersize=4.8,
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

    if x_log:
        cau_hinh_truc_x_log(ax, x_ticks)
        ax.set_xlabel("Kích thước bàn cờ n (n x n, thang log)", fontsize=11)
    else:
        ax.set_xticks(x_ticks)
        ax.set_xlabel("Kích thước bàn cờ n (n x n)", fontsize=11)

    ax.set_ylabel(nhan_y, fontsize=11)
    ax.set_title(tieu_de, fontsize=12.5, fontweight="bold", pad=12)
    ax.grid(True, which="major", linestyle="-", alpha=0.35)
    ax.grid(True, which="minor", linestyle=":", alpha=0.2)
    ax.legend(loc="upper left", fontsize=9.5, framealpha=0.92)

    plt.tight_layout()
    fig.savefig(f"charts/{ten_file_base}.png", dpi=300)
    fig.savefig(f"charts/{ten_file_base}.pdf")
    plt.close(fig)


def ve_bieu_do_so_sanh(du_lieu_all, cau_hinh_tt, tieu_de, nhan_y, ten_file_base, x_ticks):
    """Vẽ biểu đồ so sánh chung Las Vegas (đến n = 1000) và Quay lui tất định (dừng ở n = 28)."""
    fig, ax = plt.subplots(figsize=(8.4, 5.2))

    for key, ten_hien_thi, mau, marker in cau_hinh_tt:
        if key not in du_lieu_all:
            continue
        ns = sorted(du_lieu_all[key].keys())
        means = [max(sum(du_lieu_all[key][n]) / len(du_lieu_all[key][n]), 1e-4) for n in ns]
        ax.plot(ns, means, color=mau, marker=marker, linewidth=2.1, markersize=5.2,
                label=ten_hien_thi)

    ax.set_yscale("log")
    cau_hinh_truc_x_log(ax, x_ticks)
    ax.set_xlabel("Kích thước bàn cờ n (n x n, thang log)", fontsize=11)
    ax.set_ylabel(nhan_y, fontsize=11)
    ax.set_title(tieu_de, fontsize=12.5, fontweight="bold", pad=12)
    ax.grid(True, which="major", linestyle="-", alpha=0.35)
    ax.grid(True, which="minor", linestyle=":", alpha=0.2)
    ax.legend(loc="upper left", fontsize=10, framealpha=0.92)

    plt.tight_layout()
    fig.savefig(f"charts/{ten_file_base}.png", dpi=300)
    fig.savefig(f"charts/{ten_file_base}.pdf")
    plt.close(fig)


def main():
    thoi_gian, phep_toan = doc_du_lieu("raw_results.csv")
    os.makedirs("charts", exist_ok=True)

    f_las_vegas = lambda n: float(n * n)
    f_can_tren = lambda n: float(math.factorial(n))

    vach_lon = [4, 10, 20, 50, 100, 200, 500, 1000]
    vach_nho = [n for n in range(4, 29, 4)]

    cau_hinh = [
        ("Backtracking", "Quay lui tất định (dừng ở n = 28)", "#2471a3", "s"),
        ("LasVegas", "Las Vegas (ngẫu nhiên + quay lui, đến n = 1000)", "#1e8449", "o"),
    ]

    # 1. Nhóm đồ thị Thời gian thực thi (ms)
    ve_bieu_do_don(
        thoi_gian["LasVegas"], "Las Vegas", "#1e8449",
        f_las_vegas, "Lý thuyết tham chiếu: c * n^2",
        "Las Vegas: Thời gian thực thi theo kích thước bàn cờ n",
        "Thời gian thực thi trung bình (ms, thang log)",
        "lasvegas_time", x_ticks=vach_lon, x_log=True, nguong_khop=0.5
    )
    ve_bieu_do_don(
        thoi_gian["Backtracking"], "Quay lui tất định", "#2471a3",
        f_can_tren, "Cận trên lý thuyết: c * n!",
        "Quay lui tất định (tìm 1 nghiệm): Thời gian thực thi theo n",
        "Thời gian thực thi trung bình (ms, thang log)",
        "quaylui_time", x_ticks=vach_nho, x_log=False, nguong_khop=0.5
    )
    ve_bieu_do_so_sanh(
        thoi_gian, cau_hinh,
        "So sánh thời gian thực thi: Las Vegas vs Quay lui tất định",
        "Thời gian thực thi trung bình (ms, thang log)",
        "sosanh_time", x_ticks=vach_lon
    )

    # 2. Nhóm đồ thị Số phép toán cơ bản
    ve_bieu_do_don(
        phep_toan["LasVegas"], "Las Vegas", "#1e8449",
        f_las_vegas, "Lý thuyết tham chiếu: c * n^2",
        "Las Vegas: Số phép toán cơ bản theo kích thước bàn cờ n",
        "Số phép toán cơ bản trung bình (thang log)",
        "lasvegas_ops", x_ticks=vach_lon, x_log=True, nguong_khop=1000
    )
    ve_bieu_do_don(
        phep_toan["Backtracking"], "Quay lui tất định", "#2471a3",
        f_can_tren, "Cận trên lý thuyết: c * n!",
        "Quay lui tất định (tìm 1 nghiệm): Số phép toán cơ bản theo n",
        "Số phép toán cơ bản trung bình (thang log)",
        "quaylui_ops", x_ticks=vach_nho, x_log=False, nguong_khop=1000
    )
    ve_bieu_do_so_sanh(
        phep_toan, cau_hinh,
        "So sánh số phép toán cơ bản: Las Vegas vs Quay lui tất định",
        "Số phép toán cơ bản trung bình (thang log)",
        "sosanh_ops", x_ticks=vach_lon
    )

    print("Da xuat 6 bieu do (12 tep .png va .pdf) vao thu muc charts/!")


if __name__ == "__main__":
    main()
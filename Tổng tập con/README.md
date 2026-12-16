# Bài toán Tổng tập con (Subset Sum): Quay lui nhánh cận, Bitset DP, Meet-in-the-Middle

Thực nghiệm đo thời gian và số phép toán cơ bản của 3 giải thuật cho bài toán Tổng tập con (Subset Sum). Gói nộp gồm mã nguồn C++, bộ test, số liệu thô CSV, script vẽ Python và các biểu đồ PNG/PDF.

## Cấu trúc thư mục

- `solvers.h`: Cài đặt 3 giải thuật (`chayBacktracking`, `chayBitsetDP`, `chayMITM`), truy vết tập con nghiệm, đếm số phép toán cơ bản `so_phep_toan` và hàm kiểm tra nghiệm `hopLe()`.
- `unit_test.h`: 100 test tính đúng đắn (trường hợp biên, kiểm thử phủ định và đối chiếu chéo cả 3 giải thuật trên 21 bộ dữ liệu ngẫu nhiên).
- `experiment_plot.h`: Sinh 135 tệp test trong `tests/`, đo thời gian và số phép toán ghi `raw_results.csv`.
- `main.cpp`: Chương trình chính (chế độ 1: chạy tự động toàn bộ và gọi `plot.py`; chế độ 2: nhập tay mảng `a` và tổng `S`).
- `plot.py`: Script Python độc lập đọc `raw_results.csv` và xuất toàn bộ biểu đồ `.png` và `.pdf` vào `charts/`.
- `tests/`: 135 tệp test (`group1`: `S = 20001` nhỏ, `n = 10..220`; `group2`: `S ~ 10^12` lớn, `n = 10..40`; mỗi cấu hình có 5 tệp `r1..r5`).
- `raw_results.csv`: Số liệu thô của mọi lần chạy.
- `charts/`: 10 biểu đồ (mỗi biểu đồ có cả `.png` và `.pdf`):
  - Thời gian thực thi (ms): `backtracking_time`, `bitset_time`, `mitm_time`, `sosanh_time`, `sosanh_Slon_time`.
  - Số phép toán cơ bản: `backtracking_ops`, `bitset_ops`, `mitm_ops`, `sosanh_ops`, `sosanh_Slon_ops`.

## Yêu cầu và biên dịch

1. **Python 3 và thư viện vẽ biểu đồ** (để xuất biểu đồ tự động từ `plot.py`):

```bash
pip install matplotlib

```

2. **Trình biên dịch C++17 trở lên**:

```bash
g++ -O2 -std=c++17 main.cpp -o subset_sum && .\subset_sum.exe
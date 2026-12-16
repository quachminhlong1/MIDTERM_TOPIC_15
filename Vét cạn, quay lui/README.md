# Bài toán N quân hậu (đếm số nghiệm): Vét cạn, Quay lui, Quay lui Bitmask

Thực nghiệm đo thời gian và số phép toán cơ bản của 3 giải thuật. Gói nộp gồm mã nguồn C++, bộ test, số liệu thô CSV, script vẽ Python và các biểu đồ PNG/PDF.

## Cấu trúc thư mục

- `solvers.h`: 3 giải thuật (`chayVetCan`, `chayQuayLui`, `chayBitmask`), đếm số phép toán cơ bản, đáp án chuẩn `n = 1..14` (`dapAnChuan()`) và hàm kiểm tra cách đặt hợp lệ `hopLe()`.
- `unit_test.h`: 100 test tính đúng (đối chiếu đáp án chuẩn, kiểm tra nghiệm đầu tiên hợp lệ, đối chiếu chéo giữa các giải thuật).
- `experiment_plot.h`: Sinh 55 tệp test trong `tests/`, đo thời gian và số phép toán ghi `raw_results.csv`.
- `main.cpp`: Chương trình chính (chế độ 1: chạy tự động toàn bộ và gọi `plot.py`; chế độ 2: nhập tay `n`).
- `plot.py`: Script Python độc lập đọc `raw_results.csv` và xuất toàn bộ biểu đồ `.png` và `.pdf` vào `charts/`.
- `tests/`: 55 tệp test (`n = 4..14`, mỗi `n` có 5 tệp `r1..r5`).
- `raw_results.csv`: Số liệu thô của mọi lần chạy.
- `charts/`: 8 biểu đồ (mỗi biểu đồ có cả `.png` và `.pdf`):
  - Thời gian thực thi (ms): `vetcan_time`, `quaylui_time`, `bitmask_time`, `sosanh_time`.
  - Số phép toán cơ bản: `vetcan_ops`, `quaylui_ops`, `bitmask_ops`, `sosanh_ops`.

## Yêu cầu và biên dịch

1. **Python 3 và thư viện vẽ biểu đồ** (để xuất biểu đồ tự động từ `plot.py`):

```bash
pip install matplotlib

```

2. **Trình biên dịch C++17 trở lên**:

```bash
g++ -O2 -std=c++17 main.cpp -o nqueens && .\nqueens.exe
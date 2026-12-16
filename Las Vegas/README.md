# Bài toán N quân hậu - Giải thuật Las Vegas (tìm 1 nghiệm)

Thực nghiệm so sánh thời gian và số phép toán cơ bản giữa giải thuật ngẫu nhiên **Las Vegas** (đặt ngẫu nhiên `k = floor(4n / 5)` hàng đầu + quay lui giới hạn nút cho `n - k` hàng còn lại, lặp lại khi kẹt) và **Quay lui tất định** tìm 1 nghiệm. Gói nộp gồm mã nguồn C++, bộ test, số liệu thô CSV, script vẽ Python và các biểu đồ PNG/PDF.

## Cấu trúc thư mục

- `solvers.h`: Cài đặt `chayLasVegas` (hỗ trợ đến `n = 1000`), `chayQuayLuiTatDinh` (`n <= 28`), đếm  số phép toán cơ bản `so_phep_toan` và hàm kiểm tra nghiệm `hopLe()` chạy `O(n)`.
- `unit_test.h`: Bộ kiểm thử tính đúng đắn (trường hợp biên `n = 1..3`, nghiệm hợp lệ `n = 4..1000`, tính tái lập theo `seed`, đối chiếu với quay lui tất định và kiểm thử phủ định).
- `experiment_plot.h`: Sinh 180 tệp test trong `tests/`, đo thời gian và số phép toán ghi `raw_results.csv`.
- `main.cpp`: Chương trình chính (chế độ 1: chạy tự động toàn bộ và gọi `plot.py`; chế độ 2: nhập tay `n` và `seed`).
- `plot.py`: Script Python độc lập đọc `raw_results.csv` và xuất toàn bộ biểu đồ `.png` và `.pdf` vào `charts/`.
- `tests/`: 180 tệp test (`group1`: `n = 4..28`; `group2`: `n = 50, 100, ..., 1000`; mỗi `n` có 5 tệp `r1..r5` với `seed` riêng).
- `raw_results.csv`: Số liệu thô của mọi lần chạy.
- `charts/`: 6 biểu đồ (mỗi biểu đồ có cả `.png` và `.pdf`):
  - Thời gian thực thi (ms): `lasvegas_time`, `quaylui_time`, `sosanh_time`.
  - Số phép toán cơ bản: `lasvegas_ops`, `quaylui_ops`, `sosanh_ops`.

## Yêu cầu và biên dịch

1. **Python 3 và thư viện vẽ biểu đồ** (để xuất biểu đồ tự động từ `plot.py`):

```bash
pip install matplotlib

2. **Trình biên dịch C++17 trở lên** (do dùng `std::filesystem`):

```bash
g++ -O2 -std=c++17 main.cpp -o nqueens_lv && .\nqueens_lv.exe
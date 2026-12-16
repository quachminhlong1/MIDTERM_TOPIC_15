#pragma once
#include <vector>
#include <cstdlib>
#include <algorithm>
#include <chrono>

using namespace std;
using namespace std::chrono;

// Giới hạn n cho từng giải thuật (vượt quá sẽ chạy rất lâu)
const int MAX_N_VET_CAN = 11;   // n! hoán vị: n = 11 mất vài giây
const int MAX_N_QUAY_LUI = 15;
const int MAX_N_BITMASK = 16;   // về kỹ thuật hỗ trợ tới n = 31 (số nguyên 32 bit)

// Đáp án chuẩn (OEIS A000170) cho n = 1..14, dùng để kiểm tra tính đúng
inline long long dapAnChuan(int n) {
    static const long long bang[] = { 1, 0, 0, 2, 10, 4, 40, 92, 352, 724, 2680, 14200, 73712, 365596 };
    if (n < 1 || n > 14) return -1;
    return bang[n - 1];
}

// Kiểm tra một cách đặt có hợp lệ không: cot[i] là cột của quân hậu ở hàng i
inline bool hopLe(const vector<int>& cot, int n) {
    if (static_cast<int>(cot.size()) != n) return false;
    for (int i = 0; i < n; i++) {
        if (cot[i] < 0 || cot[i] >= n) return false;
        for (int j = i + 1; j < n; j++) {
            if (cot[i] == cot[j]) return false;              // cùng cột
            if (abs(cot[i] - cot[j]) == j - i) return false;  // cùng đường chéo
        }
    }
    return true;
}

struct NQueensSolver {
    int n = 0;
    long long dem_nghiem = 0;
    long long dem_phep_toan = 0;     // đếm số nút duyệt / số phép kiểm tra cơ bản
    vector<int> cot;                 // cot[i] = cột của quân ở hàng i
    vector<int> nghiem_dau_tien;     // nghiệm đầu tiên tìm được (để in ra bàn cờ)
    vector<char> da_dung_cot;        // dùng cho vét cạn và quay lui
    vector<char> cheo_xuoi;          // đường chéo r + c
    vector<char> cheo_nguoc;         // đường chéo r - c + n - 1
    vector<unsigned> bit_hang;       // bit đã chọn ở mỗi hàng (bitmask)
    unsigned day_du = 0;             // n bit 1

    void khoiTao(int n_moi) {
        n = n_moi;
        dem_nghiem = 0;
        dem_phep_toan = 0;
        cot.assign(n, 0);
        nghiem_dau_tien.clear();
        da_dung_cot.assign(n, 0);
        cheo_xuoi.assign(2 * n - 1, 0);
        cheo_nguoc.assign(2 * n - 1, 0);
        bit_hang.assign(n, 0);
        day_du = (n >= 32) ? 0xFFFFFFFFu : ((1u << n) - 1u);
    }

    // ========================================================================
    // 1. VÉT CẠN: sinh mọi hoán vị của các cột, chỉ kiểm tra đường chéo ở cuối
    // ========================================================================
    void vetCanDeQuy(int hang) {
        dem_phep_toan++;
        if (hang == n) {
            for (int i = 0; i < n; i++) {
                for (int j = i + 1; j < n; j++) {
                    dem_phep_toan++;
                    if (abs(cot[i] - cot[j]) == j - i) return;   // hai quân cùng đường chéo
                }
            }
            dem_nghiem++;
            if (dem_nghiem == 1) nghiem_dau_tien = cot;
            return;
        }
        for (int c = 0; c < n; c++) {
            if (da_dung_cot[c]) continue;
            da_dung_cot[c] = 1;
            cot[hang] = c;
            vetCanDeQuy(hang + 1);
            da_dung_cot[c] = 0;
        }
    }

    long long chayVetCan(int n_moi, double& thoi_gian_ms, long long* out_ops = nullptr, vector<int>* out_nghiem = nullptr) {
        if (n_moi < 1 || n_moi > MAX_N_VET_CAN) {
            thoi_gian_ms = -1;
            if (out_ops != nullptr) *out_ops = -1;
            if (out_nghiem != nullptr) out_nghiem->clear();
            return -1;
        }
        auto bat_dau = high_resolution_clock::now();
        khoiTao(n_moi);
        vetCanDeQuy(0);
        auto ket_thuc = high_resolution_clock::now();
        thoi_gian_ms = duration<double, milli>(ket_thuc - bat_dau).count();
        if (out_ops != nullptr) *out_ops = dem_phep_toan;
        if (out_nghiem != nullptr) *out_nghiem = nghiem_dau_tien;
        return dem_nghiem;
    }

    // ========================================================================
    // 2. QUAY LUI CẮT NHÁNH: kiểm tra xung đột O(1) bằng 3 mảng đánh dấu
    // ========================================================================
    void quayLuiDeQuy(int hang) {
        dem_phep_toan++;
        if (hang == n) {
            dem_nghiem++;
            if (dem_nghiem == 1) nghiem_dau_tien = cot;
            return;
        }
        for (int c = 0; c < n; c++) {
            int d1 = hang + c;
            int d2 = hang - c + n - 1;
            if (da_dung_cot[c] || cheo_xuoi[d1] || cheo_nguoc[d2]) continue;   // cắt nhánh
            da_dung_cot[c] = cheo_xuoi[d1] = cheo_nguoc[d2] = 1;
            cot[hang] = c;
            quayLuiDeQuy(hang + 1);
            da_dung_cot[c] = cheo_xuoi[d1] = cheo_nguoc[d2] = 0;
        }
    }

    long long chayQuayLui(int n_moi, double& thoi_gian_ms, long long* out_ops = nullptr, vector<int>* out_nghiem = nullptr) {
        if (n_moi < 1 || n_moi > MAX_N_QUAY_LUI) {
            thoi_gian_ms = -1;
            if (out_ops != nullptr) *out_ops = -1;
            if (out_nghiem != nullptr) out_nghiem->clear();
            return -1;
        }
        auto bat_dau = high_resolution_clock::now();
        khoiTao(n_moi);
        quayLuiDeQuy(0);
        auto ket_thuc = high_resolution_clock::now();
        thoi_gian_ms = duration<double, milli>(ket_thuc - bat_dau).count();
        if (out_ops != nullptr) *out_ops = dem_phep_toan;
        if (out_nghiem != nullptr) *out_nghiem = nghiem_dau_tien;
        return dem_nghiem;
    }

    // ========================================================================
    // 3. QUAY LUI BITMASK: 3 mặt nạ bit thay cho 3 mảng đánh dấu
    // ========================================================================
    void bitmaskDeQuy(int hang, unsigned cols, unsigned ld, unsigned rd) {
        dem_phep_toan++;
        if (cols == day_du) {
            dem_nghiem++;
            if (dem_nghiem == 1) {
                for (int i = 0; i < n; i++) {
                    int c = 0;
                    while (((bit_hang[i] >> c) & 1u) == 0u) c++;
                    cot[i] = c;
                }
                nghiem_dau_tien = cot;
            }
            return;
        }
        unsigned avail = day_du & ~(cols | ld | rd);   // bit 1 = ô còn an toàn
        while (avail) {
            unsigned bit = avail & (~avail + 1u);       // lấy bit 1 thấp nhất
            avail ^= bit;
            if (dem_nghiem == 0) bit_hang[hang] = bit;
            bitmaskDeQuy(hang + 1, cols | bit, ((ld | bit) << 1) & day_du, (rd | bit) >> 1);
        }
    }

    long long chayBitmask(int n_moi, double& thoi_gian_ms, long long* out_ops = nullptr, vector<int>* out_nghiem = nullptr) {
        if (n_moi < 1 || n_moi > MAX_N_BITMASK) {
            thoi_gian_ms = -1;
            if (out_ops != nullptr) *out_ops = -1;
            if (out_nghiem != nullptr) out_nghiem->clear();
            return -1;
        }
        auto bat_dau = high_resolution_clock::now();
        khoiTao(n_moi);
        bitmaskDeQuy(0, 0u, 0u, 0u);
        auto ket_thuc = high_resolution_clock::now();
        thoi_gian_ms = duration<double, milli>(ket_thuc - bat_dau).count();
        if (out_ops != nullptr) *out_ops = dem_phep_toan;
        if (out_nghiem != nullptr) *out_nghiem = nghiem_dau_tien;
        return dem_nghiem;
    }
};
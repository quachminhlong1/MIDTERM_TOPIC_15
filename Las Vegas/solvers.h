#pragma once
#include <vector>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
#include <chrono>
#include <random>

using namespace std;
using namespace std::chrono;

// Giới hạn n cho từng giải thuật
const int MAX_N_LAS_VEGAS = 1000;       // Las Vegas: thử đến n = 1000 (mỗi lần thử tốn O(n^2))
const int MAX_N_QUAY_LUI_1_NGHIEM = 28; // Quay lui tất định tìm 1 nghiệm: n lớn hơn chạy rất lâu

// Kiểm tra một cách đặt có hợp lệ không: cot[i] là cột của quân hậu ở hàng i
// (dùng mảng đánh dấu nên chạy O(n), kiểm được cả n = 1000)
inline bool hopLe(const vector<int>& cot, int n) {
    if (static_cast<int>(cot.size()) != n) return false;
    vector<char> cot_dung(n, 0), cheo_xuoi(2 * n, 0), cheo_nguoc(2 * n, 0);
    for (int i = 0; i < n; i++) {
        int c = cot[i];
        if (c < 0 || c >= n) return false;
        int d1 = i + c, d2 = i - c + n - 1;
        if (cot_dung[c] || cheo_xuoi[d1] || cheo_nguoc[d2]) return false;   // cùng cột hoặc cùng đường chéo
        cot_dung[c] = cheo_xuoi[d1] = cheo_nguoc[d2] = 1;
    }
    return true;
}

// Bài toán n quân hậu có nghiệm khi và chỉ khi n = 1 hoặc n >= 4
inline bool coNghiem(int n) { return n == 1 || n >= 4; }

struct NQueensLasVegas {
    int n = 0;
    vector<int> cot;              // cot[i] = cột của quân ở hàng i
    vector<char> da_dung_cot;     // đánh dấu cột đã có quân
    vector<char> cheo_xuoi;       // đường chéo r + c
    vector<char> cheo_nguoc;      // đường chéo r - c + n - 1
    mt19937_64 rng;

    long long so_lan_thu = 0;       // số lần thử (mỗi lần thất bại là một lần làm lại từ đầu)
    long long so_nut_quay_lui = 0;  // tổng số nút đã duyệt trong các lần quay lui
    long long so_phep_toan = 0;     // tổng số phép kiểm tra an toàn & bước duyệt cơ bản
    long long gioi_han_nut = 0;     // giới hạn số nút quay lui cho MỘT lần thử
    int so_hang_ngau_nhien = 0;     // k: số hàng đầu đặt ngẫu nhiên
    long long nut_lan_nay = 0;

    // Số hàng đặt ngẫu nhiên: khoảng 80% số hàng, phần còn lại để quay lui hoàn thiện.
    static int chonSoHangNgauNhien(int n) { return max(0, (n * 4) / 5); }

    void khoiTaoChung(int n_moi) {
        n = n_moi;
        cot.assign(n, 0);
        da_dung_cot.assign(n, 0);
        cheo_xuoi.assign(2 * n, 0);
        cheo_nguoc.assign(2 * n, 0);
        so_lan_thu = 0;
        so_nut_quay_lui = 0;
        so_phep_toan = 0;
    }

    void khoiTaoLasVegas(int n_moi, unsigned long long seed) {
        khoiTaoChung(n_moi);
        rng.seed(seed);
        so_hang_ngau_nhien = chonSoHangNgauNhien(n);
        gioi_han_nut = 20LL * n + 200;
    }

    void datQuan(int hang, int c)  { da_dung_cot[c] = cheo_xuoi[hang + c] = cheo_nguoc[hang - c + n - 1] = 1; cot[hang] = c; }
    void goQuan(int hang, int c)   { da_dung_cot[c] = cheo_xuoi[hang + c] = cheo_nguoc[hang - c + n - 1] = 0; }
    bool anToan(int hang, int c) const { return !da_dung_cot[c] && !cheo_xuoi[hang + c] && !cheo_nguoc[hang - c + n - 1]; }

    // Quay lui hoàn thiện các hàng từ `hang` trở đi. Trả về true nếu đặt đủ n hàng.
    bool quayLui(int hang, bool& het_gioi_han) {
        if (hang == n) return true;
        for (int c = 0; c < n; c++) {
            so_phep_toan++;
            if (!anToan(hang, c)) continue;
            if (++so_nut_quay_lui, ++nut_lan_nay > gioi_han_nut) { het_gioi_han = true; return false; }
            datQuan(hang, c);
            if (quayLui(hang + 1, het_gioi_han)) return true;
            goQuan(hang, c);
            if (het_gioi_han) return false;
        }
        return false;
    }

    // Một lần thử Las Vegas:
    //  1) đặt ngẫu nhiên từng hàng (chọn đều ngẫu nhiên trong các cột còn an toàn) cho k hàng đầu;
    //  2) quay lui cho n - k hàng còn lại (có giới hạn số nút).
    bool motLanThu() {
        fill(da_dung_cot.begin(), da_dung_cot.end(), 0);
        fill(cheo_xuoi.begin(), cheo_xuoi.end(), 0);
        fill(cheo_nguoc.begin(), cheo_nguoc.end(), 0);

        static thread_local vector<int> ung_vien;
        for (int hang = 0; hang < so_hang_ngau_nhien; hang++) {
            ung_vien.clear();
            for (int c = 0; c < n; c++) {
                so_phep_toan++;
                if (anToan(hang, c)) ung_vien.push_back(c);
            }
            if (ung_vien.empty()) return false;                       // kẹt ở giai đoạn ngẫu nhiên
            datQuan(hang, ung_vien[rng() % ung_vien.size()]);
        }
        nut_lan_nay = 0;
        bool het_gioi_han = false;
        return quayLui(so_hang_ngau_nhien, het_gioi_han);
    }

    // Giải thuật Las Vegas: lặp lại cho tới khi tìm được nghiệm.
    bool chayLasVegas(int n_moi, unsigned long long seed, double& thoi_gian_ms, vector<int>* out_nghiem = nullptr) {
        if (n_moi < 1 || n_moi > MAX_N_LAS_VEGAS) {
            thoi_gian_ms = -1;
            if (out_nghiem != nullptr) out_nghiem->clear();
            return false;
        }
        auto bat_dau = high_resolution_clock::now();
        khoiTaoLasVegas(n_moi, seed);
        bool tim_thay = false;
        if (n == 1) {
            cot[0] = 0;
            so_lan_thu = 1;
            so_phep_toan = 1;
            tim_thay = true;
        } else if (coNghiem(n)) {                                     // n = 2, 3 vô nghiệm: không lặp vô hạn
            do { so_lan_thu++; } while (!motLanThu());
            tim_thay = true;
        }
        auto ket_thuc = high_resolution_clock::now();
        thoi_gian_ms = duration<double, milli>(ket_thuc - bat_dau).count();
        if (out_nghiem != nullptr) { if (tim_thay) *out_nghiem = cot; else out_nghiem->clear(); }
        return tim_thay;
    }

    // ========================================================================
    // So sánh: quay lui tất định (thử cột từ trái sang phải), dừng ở nghiệm đầu tiên
    // ========================================================================
    bool quayLuiTatDinh(int hang) {
        if (hang == n) return true;
        for (int c = 0; c < n; c++) {
            so_phep_toan++;
            if (!anToan(hang, c)) continue;
            so_nut_quay_lui++;
            datQuan(hang, c);
            if (quayLuiTatDinh(hang + 1)) return true;
            goQuan(hang, c);
        }
        return false;
    }

    bool chayQuayLuiTatDinh(int n_moi, double& thoi_gian_ms, vector<int>* out_nghiem = nullptr) {
        if (n_moi < 1 || n_moi > MAX_N_QUAY_LUI_1_NGHIEM) {
            thoi_gian_ms = -1;
            if (out_nghiem != nullptr) out_nghiem->clear();
            return false;
        }
        auto bat_dau = high_resolution_clock::now();
        khoiTaoChung(n_moi);
        so_lan_thu = 1;
        bool tim_thay = quayLuiTatDinh(0);
        auto ket_thuc = high_resolution_clock::now();
        thoi_gian_ms = duration<double, milli>(ket_thuc - bat_dau).count();
        if (out_nghiem != nullptr) { if (tim_thay) *out_nghiem = cot; else out_nghiem->clear(); }
        return tim_thay;
    }
};
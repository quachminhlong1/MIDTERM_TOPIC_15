#pragma once
#include <vector>
#include <cstdint>
#include <algorithm>
#include <chrono>

using namespace std;
using namespace std::chrono;

// Giới hạn kích thước cho từng giải thuật
const int MAX_N_BACKTRACKING = 32;          // Quay lui nhánh cận: O(2^n), n > 32 chạy rất lâu
const int MAX_N_MITM = 42;                  // Meet-in-the-Middle: O(2^(n/2)), n = 40 -> 2^20 ~ 10^6 phần tử mỗi nửa
const long long MAX_S_BITSET = 500000LL;    // Bitset DP: O(n * S / 64), S quá lớn sẽ tốn bộ nhớ/thời gian

// Kiểm tra một tập con nghiệm (danh sách chỉ số) có hợp lệ và có tổng đúng bằng S không
inline bool hopLe(const vector<long long>& a, long long S, const vector<int>& chi_so) {
    long long tong = 0;
    vector<char> da_chon(a.size(), 0);
    for (int idx : chi_so) {
        if (idx < 0 || idx >= static_cast<int>(a.size())) return false;
        if (da_chon[idx]) return false;     // không được chọn trùng 1 phần tử nhiều lần
        da_chon[idx] = 1;
        tong += a[idx];
    }
    return tong == S;
}

struct SubsetSumSolver {
    int n = 0;
    long long S = 0;
    long long so_phep_toan = 0;     // đếm số phép toán cơ bản
    vector<int> nghiem_chi_so;      // lưu chỉ số các phần tử tạo thành tổng S (nếu tìm thấy)

    // ========================================================================
    // 1. QUAY LUI CẮT NHÁNH (Backtracking + Branch & Bound)
    //    - Sắp xếp giảm dần để thử phần tử lớn trước, sớm chạm hoặc vượt S
    //    - Dùng tổng hậu tố (suffix sum) để cắt nhánh khi tổng hiện tại + phần còn lại < S
    // ========================================================================
    vector<pair<long long, int>> arr_sorted;
    vector<long long> suffix_sum;
    vector<int> chon_tam;

    bool backtrackDFS(int idx, long long tong_hien_tai) {
        so_phep_toan++;
        if (tong_hien_tai == S) {
            nghiem_chi_so = chon_tam;
            return true;
        }
        if (idx == n) return false;
        if (tong_hien_tai > S) return false;
        if (tong_hien_tai + suffix_sum[idx] < S) return false;   // cắt nhánh tổng hậu tố

        // Nhánh 1: chọn phần tử arr_sorted[idx]
        if (tong_hien_tai + arr_sorted[idx].first <= S) {
            chon_tam.push_back(arr_sorted[idx].second);
            if (backtrackDFS(idx + 1, tong_hien_tai + arr_sorted[idx].first)) return true;
            chon_tam.pop_back();
        }

        // Nhánh 2: không chọn phần tử arr_sorted[idx]
        return backtrackDFS(idx + 1, tong_hien_tai);
    }

    int chayBacktracking(const vector<long long>& a, long long target, double& thoi_gian_ms,
                         long long* out_ops = nullptr, vector<int>* out_nghiem = nullptr) {
        n = static_cast<int>(a.size());
        S = target;
        if (n > MAX_N_BACKTRACKING || S < 0) {
            thoi_gian_ms = -1;
            if (out_ops != nullptr) *out_ops = -1;
            if (out_nghiem != nullptr) out_nghiem->clear();
            return -1;
        }

        auto bat_dau = high_resolution_clock::now();
        so_phep_toan = 0;
        nghiem_chi_so.clear();
        chon_tam.clear();

        arr_sorted.resize(n);
        for (int i = 0; i < n; i++) {
            arr_sorted[i] = { a[i], i };
            so_phep_toan++;
        }
        sort(arr_sorted.begin(), arr_sorted.end(), greater<pair<long long, int>>());
        int log2_n = 0;
        while ((1 << (log2_n + 1)) <= n) log2_n++;
        so_phep_toan += static_cast<long long>(n) * max(1, log2_n);

        suffix_sum.assign(n + 1, 0);
        for (int i = n - 1; i >= 0; i--) {
            suffix_sum[i] = suffix_sum[i + 1] + arr_sorted[i].first;
            so_phep_toan++;
        }

        bool tim_thay = backtrackDFS(0, 0);
        sort(nghiem_chi_so.begin(), nghiem_chi_so.end());

        auto ket_thuc = high_resolution_clock::now();
        thoi_gian_ms = duration<double, milli>(ket_thuc - bat_dau).count();
        if (out_ops != nullptr) *out_ops = so_phep_toan;
        if (out_nghiem != nullptr) *out_nghiem = nghiem_chi_so;
        return tim_thay ? 1 : 0;
    }

    // ========================================================================
    // 2. QUY HOẠCH ĐỘNG BITSET (Bitset DP)
    //    - Nén 64 trạng thái tổng vào một số nguyên 64-bit (uint64_t)
    //    - Độ phức tạp thời gian: O(n * S / 64), truy vết nghiệm qua bảng trạng thái
    // ========================================================================
    int chayBitsetDP(const vector<long long>& a, long long target, double& thoi_gian_ms,
                     long long* out_ops = nullptr, vector<int>* out_nghiem = nullptr) {
        n = static_cast<int>(a.size());
        S = target;
        if (S < 0 || S > MAX_S_BITSET) {
            thoi_gian_ms = -1;
            if (out_ops != nullptr) *out_ops = -1;
            if (out_nghiem != nullptr) out_nghiem->clear();
            return -1;
        }

        auto bat_dau = high_resolution_clock::now();
        so_phep_toan = 0;
        nghiem_chi_so.clear();

        int s_int = static_cast<int>(S);
        int so_tu = (s_int >> 6) + 1;   // ceil((S + 1) / 64) từ 64-bit
        // Lưu lịch sử bitset theo từng bước để truy vết nghiệm
        vector<vector<uint64_t>> dp(n + 1, vector<uint64_t>(so_tu, 0ULL));
        dp[0][0] = 1ULL;
        so_phep_toan++;

        int bit_cuoi = s_int & 63;
        uint64_t mat_na_cuoi = (bit_cuoi == 63) ? ~0ULL : ((1ULL << (bit_cuoi + 1)) - 1ULL);

        for (int i = 0; i < n; i++) {
            dp[i + 1] = dp[i];
            long long val = a[i];
            if (val < 0 || val > S) {
                so_phep_toan += so_tu;
                continue;
            }
            int shift = static_cast<int>(val);
            int word_shift = shift >> 6;
            int bit_shift = shift & 63;

            if (bit_shift == 0) {
                for (int w = word_shift; w < so_tu; w++) {
                    dp[i + 1][w] |= dp[i][w - word_shift];
                    so_phep_toan++;
                }
            } else {
                int inv_shift = 64 - bit_shift;
                for (int w = word_shift; w < so_tu; w++) {
                    uint64_t v = dp[i][w - word_shift] << bit_shift;
                    if (w - word_shift - 1 >= 0) {
                        v |= (dp[i][w - word_shift - 1] >> inv_shift);
                    }
                    dp[i + 1][w] |= v;
                    so_phep_toan++;
                }
            }
            dp[i + 1][so_tu - 1] &= mat_na_cuoi;
        }

        bool tim_thay = ((dp[n][s_int >> 6] >> (s_int & 63)) & 1ULL) != 0ULL;
        if (tim_thay) {
            int cur = s_int;
            for (int i = n; i >= 1; i--) {
                so_phep_toan++;
                bool co_truoc = ((dp[i - 1][cur >> 6] >> (cur & 63)) & 1ULL) != 0ULL;
                if (!co_truoc) {
                    nghiem_chi_so.push_back(i - 1);
                    cur -= static_cast<int>(a[i - 1]);
                }
            }
            reverse(nghiem_chi_so.begin(), nghiem_chi_so.end());
        }

        auto ket_thuc = high_resolution_clock::now();
        thoi_gian_ms = duration<double, milli>(ket_thuc - bat_dau).count();
        if (out_ops != nullptr) *out_ops = so_phep_toan;
        if (out_nghiem != nullptr) *out_nghiem = nghiem_chi_so;
        return tim_thay ? 1 : 0;
    }

    // ========================================================================
    // 3. GẶP NHAU Ở GIỮA (Meet-in-the-Middle - MITM)
    //    - Chia mảng thành 2 nửa kích thước n/2 và n - n/2
    //    - Sinh tất cả tổng tập con của mỗi nửa: O(2^(n/2))
    //    - Sắp xếp 2 danh sách tổng và dùng hai con trỏ tìm cặp có tổng bằng S
    // ========================================================================
    struct TongCon {
        long long tong;
        uint32_t mask;
        bool operator<(const TongCon& other) const { return tong < other.tong; }
    };

    void sinhNua(const vector<long long>& a, int bat_dau_idx, int do_dai, vector<TongCon>& ds) {
        int so_tt = 1 << do_dai;
        ds.resize(so_tt);
        ds[0] = { 0LL, 0u };
        so_phep_toan++;
        for (int b = 0; b < do_dai; b++) {
            int buoc = 1 << b;
            long long val = a[bat_dau_idx + b];
            for (int m = 0; m < buoc; m++) {
                ds[m + buoc] = { ds[m].tong + val, ds[m].mask | (1u << b) };
                so_phep_toan++;
            }
        }
    }

    int chayMITM(const vector<long long>& a, long long target, double& thoi_gian_ms,
                 long long* out_ops = nullptr, vector<int>* out_nghiem = nullptr) {
        n = static_cast<int>(a.size());
        S = target;
        if (n > MAX_N_MITM || S < 0) {
            thoi_gian_ms = -1;
            if (out_ops != nullptr) *out_ops = -1;
            if (out_nghiem != nullptr) out_nghiem->clear();
            return -1;
        }

        auto bat_dau = high_resolution_clock::now();
        so_phep_toan = 0;
        nghiem_chi_so.clear();

        int n1 = n / 2;
        int n2 = n - n1;
        vector<TongCon> trai, phai;
        sinhNua(a, 0, n1, trai);
        sinhNua(a, n1, n2, phai);

        sort(trai.begin(), trai.end());
        sort(phai.begin(), phai.end());
        so_phep_toan += static_cast<long long>(trai.size()) * max(1, n1);
        so_phep_toan += static_cast<long long>(phai.size()) * max(1, n2);

        int i = 0;
        int j = static_cast<int>(phai.size()) - 1;
        bool tim_thay = false;

        while (i < static_cast<int>(trai.size()) && j >= 0) {
            so_phep_toan++;
            long long tong = trai[i].tong + phai[j].tong;
            if (tong == S) {
                tim_thay = true;
                for (int b = 0; b < n1; b++) {
                    if ((trai[i].mask >> b) & 1u) nghiem_chi_so.push_back(b);
                }
                for (int b = 0; b < n2; b++) {
                    if ((phai[j].mask >> b) & 1u) nghiem_chi_so.push_back(n1 + b);
                }
                break;
            } else if (tong < S) {
                i++;
            } else {
                j--;
            }
        }

        auto ket_thuc = high_resolution_clock::now();
        thoi_gian_ms = duration<double, milli>(ket_thuc - bat_dau).count();
        if (out_ops != nullptr) *out_ops = so_phep_toan;
        if (out_nghiem != nullptr) *out_nghiem = nghiem_chi_so;
        return tim_thay ? 1 : 0;
    }
};
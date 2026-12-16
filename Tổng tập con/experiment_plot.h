#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <filesystem>
#include <random>
#include "solvers.h"

using namespace std;
namespace fs = std::filesystem;

const int SO_LAN_LAP = 5;   // mỗi cấu hình (nhóm, n) có 5 tệp test độc lập r1..r5

// Group 1 (S nhỏ cố định = 20001): Bitset DP phát huy thế mạnh, cả 3 thuật toán chạy được ở n <= 32
const long long S_GROUP1 = 20001LL;
const vector<int> CAC_N_GROUP1 = { 10, 14, 18, 22, 26, 30, 32, 36, 40, 60, 80, 100, 140, 180, 220 };

// Group 2 (S rất lớn ~ 10^12): Bitset DP không khả thi; đo Backtracking (n <= 32) và MITM (n <= 40)
const vector<int> CAC_N_GROUP2 = { 10, 14, 18, 22, 26, 28, 30, 32, 34, 36, 38, 40 };

// ============================================================================
// PHẦN 1: SINH BỘ TEST (định dạng mỗi tệp: dòng 1 là "n S", dòng 2 là n số nguyên)
// ============================================================================
inline string tenTep(int group, int n, int lan) {
    ostringstream os;
    os << "group" << group << "_n" << setw(3) << setfill('0') << n << "_r" << lan << ".txt";
    return os.str();
}

inline void sinhBoTestThucNghiem() {
    cout << "\n=== SINH BO TEST ===\n";
    fs::create_directories("tests");
    for (auto& e : fs::directory_iterator("tests")) {
        if (e.path().extension() == ".txt") fs::remove(e.path());
    }

    mt19937_64 rng(20261211ULL);
    int dem = 0;

    // Sinh Group 1: S = 20001 (lẻ), các phần tử chẵn trong [2..2400] (trường hợp xấu nhất của nhánh cận)
    for (int n : CAC_N_GROUP1) {
        for (int lan = 1; lan <= SO_LAN_LAP; lan++) {
            ofstream f("tests/" + tenTep(1, n, lan));
            f << n << " " << S_GROUP1 << "\n";
            for (int i = 0; i < n; i++) {
                long long val = 2LL * (1 + static_cast<long long>(rng() % 1200));
                f << val << (i + 1 < n ? ' ' : '\n');
            }
            dem++;
        }
    }

    // Sinh Group 2: S rất lớn (~ 10^12, lẻ), phần tử chẵn ~ 10^11
    for (int n : CAC_N_GROUP2) {
        for (int lan = 1; lan <= SO_LAN_LAP; lan++) {
            ofstream f("tests/" + tenTep(2, n, lan));
            long long S_lon = 1000000000001LL + 2LL * static_cast<long long>(rng() % 50000000000LL);
            f << n << " " << S_lon << "\n";
            for (int i = 0; i < n; i++) {
                long long val = 2LL * (10000000000LL + static_cast<long long>(rng() % 90000000000LL));
                f << val << (i + 1 < n ? ' ' : '\n');
            }
            dem++;
        }
    }

    cout << "Da sinh " << dem << " tep trong thu muc tests/ (group1: S nho = " << S_GROUP1
         << ", group2: S lon ~ 10^12, moi muc n co " << SO_LAN_LAP << " tep)\n";
}

// ============================================================================
// PHẦN 2: ĐO THỜI GIAN & SỐ PHÉP TOÁN -> GHI raw_results.csv
// ============================================================================
inline void chayDoThucNghiemCSV() {
    cout << "\n=== DO THUC NGHIEM -> raw_results.csv ===\n";
    if (!fs::exists("tests")) {
        cout << "Khong tim thay thu muc tests/, hay sinh bo test truoc.\n";
        return;
    }

    vector<string> ds_tep;
    for (auto& e : fs::directory_iterator("tests")) {
        string ten = e.path().filename().string();
        if (ten.rfind("group", 0) == 0) ds_tep.push_back(ten);
    }
    sort(ds_tep.begin(), ds_tep.end());

    // Warm-up CPU/cache trước khi đo chính thức
    {
        SubsetSumSolver warm;
        vector<long long> w(20, 2);
        double ms; long long ops;
        warm.chayBacktracking(w, 21, ms, &ops);
        warm.chayBitsetDP(w, 20001, ms, &ops);
        warm.chayMITM(w, 21, ms, &ops);
    }

    ofstream csv("raw_results.csv");
    csv << "Nhom,File,n,S,ThuatToan,KetQua,HopLe,ThoiGian_ms,SoPhepToan\n";
    int so_sai = 0, stt = 0;

    for (const string& ten : ds_tep) {
        ifstream f("tests/" + ten);
        int n; long long S;
        if (!(f >> n >> S)) continue;
        vector<long long> a(n);
        for (int i = 0; i < n; i++) f >> a[i];

        string nhom = ten.substr(0, ten.find('_'));
        stt++;
        cout << "  [" << stt << "/" << ds_tep.size() << "] " << ten << " ..." << flush;

        int kq_chung = -1;
        auto ghi = [&](const string& tt, int kq, bool hl, double ms, long long ops) {
            if (kq_chung == -1) kq_chung = kq;
            else if (kq != kq_chung) so_sai++;
            if (!hl) so_sai++;
            csv << nhom << "," << ten << "," << n << "," << S << "," << tt << "," << kq << ","
                << (hl ? 1 : 0) << "," << fixed << setprecision(4) << ms << "," << ops << "\n";
        };

        double ms;
        long long ops;
        vector<int> nghiem;
        SubsetSumSolver s;

        if (n <= MAX_N_BACKTRACKING) {
            int kq = s.chayBacktracking(a, S, ms, &ops, &nghiem);
            ghi("Backtracking", kq, kq == 1 ? hopLe(a, S, nghiem) : nghiem.empty(), ms, ops);
        }
        if (S <= MAX_S_BITSET) {
            int kq = s.chayBitsetDP(a, S, ms, &ops, &nghiem);
            ghi("Bitset_DP", kq, kq == 1 ? hopLe(a, S, nghiem) : nghiem.empty(), ms, ops);
        }
        if (n <= MAX_N_MITM) {
            int kq = s.chayMITM(a, S, ms, &ops, &nghiem);
            ghi("MITM", kq, kq == 1 ? hopLe(a, S, nghiem) : nghiem.empty(), ms, ops);
        }
        cout << " xong\n";
    }
    csv.close();
    cout << "Da ghi raw_results.csv. So dong sai lech: " << so_sai << (so_sai == 0 ? " (tat ca dung)" : " (CAN KIEM TRA)") << "\n";
}
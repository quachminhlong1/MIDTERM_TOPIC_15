#pragma once
#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <string>
#include <vector>
#include <algorithm>
#include <filesystem>
#include "solvers.h"

using namespace std;
namespace fs = std::filesystem;

const int SO_LAN_LAP = 5;        // mỗi mức n có 5 tệp test (r1..r5), mỗi tệp đo 1 lần
const int N_NHO_NHAT = 4;
const int N_GROUP1_MAX = 11;     // Group 1: n = 4..11, ba giải thuật
const int N_GROUP2_MAX = 14;     // Group 2: n = 12..14, chỉ quay lui và bitmask

// ============================================================================
// PHẦN 1: SINH BỘ TEST
// ============================================================================
inline string tenTep(int group, int n, int lan) {
    ostringstream os;
    os << "group" << group << "_n" << setw(2) << setfill('0') << n << "_r" << lan << ".txt";
    return os.str();
}

inline void sinhBoTestThucNghiem() {
    cout << "\n=== SINH BO TEST ===\n";
    fs::create_directories("tests");
    for (auto& e : fs::directory_iterator("tests")) {
        if (e.path().extension() == ".txt") fs::remove(e.path());
    }

    int dem = 0;
    for (int n = N_NHO_NHAT; n <= N_GROUP2_MAX; n++) {
        int group = (n <= N_GROUP1_MAX) ? 1 : 2;
        for (int lan = 1; lan <= SO_LAN_LAP; lan++) {
            ofstream f("tests/" + tenTep(group, n, lan));
            f << n << " " << dapAnChuan(n) << "\n";
            dem++;
        }
    }
    cout << "Da sinh " << dem << " tep trong thu muc tests/ (n = " << N_NHO_NHAT << ".." << N_GROUP2_MAX
         << ", moi n co " << SO_LAN_LAP << " tep)\n";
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
        NQueensSolver warm;
        double ms; long long ops;
        warm.chayVetCan(8, ms, &ops);
        warm.chayQuayLui(10, ms, &ops);
        warm.chayBitmask(10, ms, &ops);
    }

    ofstream csv("raw_results.csv");
    csv << "Nhom,File,n,ThuatToan,KetQua,DapAn,ThoiGian_ms,SoPhepToan\n";
    int so_sai = 0, stt = 0;

    for (const string& ten : ds_tep) {
        ifstream f("tests/" + ten);
        int n; long long dap_an;
        if (!(f >> n >> dap_an)) continue;
        string nhom = ten.substr(0, ten.find('_'));
        stt++;
        cout << "  [" << stt << "/" << ds_tep.size() << "] " << ten << " ..." << flush;

        auto ghi = [&](const string& tt, long long kq, double ms, long long ops) {
            if (kq != dap_an) so_sai++;
            csv << nhom << "," << ten << "," << n << "," << tt << "," << kq << "," << dap_an
                << "," << fixed << setprecision(4) << ms << "," << ops << "\n";
        };

        double ms;
        long long ops;
        NQueensSolver s;
        if (n <= MAX_N_VET_CAN) { long long kq = s.chayVetCan(n, ms, &ops); ghi("BruteForce", kq, ms, ops); }
        { long long kq = s.chayQuayLui(n, ms, &ops); ghi("Backtracking", kq, ms, ops); }
        { long long kq = s.chayBitmask(n, ms, &ops); ghi("Bitmask", kq, ms, ops); }
        cout << " xong\n";
    }
    csv.close();
    cout << "Da ghi raw_results.csv. So dong sai dap an: " << so_sai << (so_sai == 0 ? " (tat ca dung)" : " (CAN KIEM TRA)") << "\n";
}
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

const int SO_LAN_LAP = 5;        // mỗi mức n có 5 tệp test (r1..r5), mỗi tệp đo 1 lần với 1 seed riêng
const int N_NHO_NHAT = 4;
const int N_GROUP1_MAX = 28;     // Group 1: n = 4..28, Las Vegas và quay lui tất định
// Group 2: n lớn, chỉ chạy Las Vegas (quay lui tất định không còn chạy nổi)
const vector<int> CAC_N_GROUP2 = { 50, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000 };

// ============================================================================
// PHẦN 1: SINH BỘ TEST
// ============================================================================
inline string tenTep(int group, int n, int lan) {
    ostringstream os;
    os << "group" << group << "_n" << setw(4) << setfill('0') << n << "_r" << lan << ".txt";
    return os.str();
}

inline unsigned long long seedCua(int n, int lan) { return 100ULL * n + lan; }

inline void sinhBoTestThucNghiem() {
    cout << "\n=== SINH BO TEST ===\n";
    fs::create_directories("tests");
    for (auto& e : fs::directory_iterator("tests")) {
        if (e.path().extension() == ".txt") fs::remove(e.path());
    }

    int dem = 0;
    vector<pair<int, int>> ds;
    for (int n = N_NHO_NHAT; n <= N_GROUP1_MAX; n++) ds.push_back({ 1, n });
    for (int n : CAC_N_GROUP2) ds.push_back({ 2, n });
    for (auto& gn : ds) {
        for (int lan = 1; lan <= SO_LAN_LAP; lan++) {
            ofstream f("tests/" + tenTep(gn.first, gn.second, lan));
            f << gn.second << " " << seedCua(gn.second, lan) << "\n";
            dem++;
        }
    }
    cout << "Da sinh " << dem << " tep trong thu muc tests/ (group1: n = " << N_NHO_NHAT << ".." << N_GROUP1_MAX
         << ", group2: n = 50..1000, moi n co " << SO_LAN_LAP << " tep)\n";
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
        NQueensLasVegas warm;
        double ms;
        warm.chayLasVegas(50, 1, ms);
        warm.chayQuayLuiTatDinh(14, ms);
    }

    ofstream csv("raw_results.csv");
    csv << "Nhom,File,n,Seed,ThuatToan,HopLe,SoLanThu,ThoiGian_ms,SoPhepToan\n";
    int so_sai = 0, stt = 0;

    for (const string& ten : ds_tep) {
        ifstream f("tests/" + ten);
        int n; unsigned long long seed;
        if (!(f >> n >> seed)) continue;
        string nhom = ten.substr(0, ten.find('_'));
        stt++;
        cout << "  [" << stt << "/" << ds_tep.size() << "] " << ten << " ..." << flush;

        auto ghi = [&](const string& tt, bool hop_le, long long so_lan, double ms, long long ops) {
            if (!hop_le) so_sai++;
            csv << nhom << "," << ten << "," << n << "," << seed << "," << tt << "," << (hop_le ? 1 : 0)
                << "," << so_lan << "," << fixed << setprecision(4) << ms << "," << ops << "\n";
        };

        double ms;
        vector<int> nghiem;
        {
            NQueensLasVegas lv;
            lv.chayLasVegas(n, seed, ms, &nghiem);
            ghi("LasVegas", hopLe(nghiem, n), lv.so_lan_thu, ms, lv.so_phep_toan);
        }
        if (n <= MAX_N_QUAY_LUI_1_NGHIEM) {
            NQueensLasVegas ql;
            ql.chayQuayLuiTatDinh(n, ms, &nghiem);
            ghi("Backtracking", hopLe(nghiem, n), 1, ms, ql.so_phep_toan);
        }
        cout << " xong\n";
    }
    csv.close();
    cout << "Da ghi raw_results.csv. So nghiem khong hop le: " << so_sai << (so_sai == 0 ? " (tat ca dung)" : " (CAN KIEM TRA)") << "\n";
}
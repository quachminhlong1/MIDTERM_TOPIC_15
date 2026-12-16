#ifdef _MSC_VER
#pragma warning(disable : 4244)
#endif

#include <iostream>
#include <fstream>
#include <cstdlib>
#include <random>
#include "solvers.h"
#include "unit_test.h"
#include "experiment_plot.h"

using namespace std;

void inBanCo(const vector<int>& cot) {
    for (size_t r = 0; r < cot.size(); r++) {
        cout << "   ";
        for (size_t c = 0; c < cot.size(); c++) cout << (cot[r] == static_cast<int>(c) ? "Q " : ". ");
        cout << "\n";
    }
}

void testThuCong() {
    int n;
    unsigned long long seed = 0;
    cout << "\nNhap n (1.." << MAX_N_LAS_VEGAS << "): ";
    if (!(cin >> n) || n < 1 || n > MAX_N_LAS_VEGAS) {
        cout << "n ngoai khoang cho phep (1.." << MAX_N_LAS_VEGAS << ").\n";
        return;
    }
    cout << "Nhap seed (so nguyen, 0 = ngau nhien theo may): ";
    if (!(cin >> seed)) seed = 0;
    if (seed == 0) seed = random_device{}();

    NQueensLasVegas lv;
    double t;
    vector<int> nghiem;
    bool ok = lv.chayLasVegas(n, seed, t, &nghiem);

    cout << "\n--- KET QUA LAS VEGAS (n = " << n << ", seed = " << seed << ") ---\n";
    if (!ok) {
        cout << "Khong co cach dat nao hop le voi n nay (n = 2, 3).\n";
        return;
    }

    cout << "So hang dat ngau nhien (k) : " << lv.so_hang_ngau_nhien << " / " << n << "\n";
    cout << "So lan thu                 : " << lv.so_lan_thu << "\n";
    cout << "Tong so nut quay lui       : " << lv.so_nut_quay_lui << "\n";
    cout << "Tong so phep toan co ban   : " << lv.so_phep_toan << "\n";
    cout << "Thoi gian                  : " << t << " ms\n";
    cout << "Kiem tra hop le            : " << (hopLe(nghiem, n) ? "DUNG" : "SAI") << "\n";

    if (n <= 40) {
        cout << "\nNghiem tim duoc (hang i dat quan o cot cot[i]):\n   { ";
        for (int i = 0; i < n; i++) cout << nghiem[i] << (i + 1 < n ? ", " : " ");
        cout << "}\n";
        inBanCo(nghiem);
    } else {
        ofstream f("nghiem.txt");
        f << n << "\n";
        for (int i = 0; i < n; i++) f << nghiem[i] << (i + 1 < n ? ' ' : '\n');
        cout << "\nn lon nen khong in ban co. Da ghi nghiem (cot cua tung hang) vao nghiem.txt\n";
    }

    if (n <= MAX_N_QUAY_LUI_1_NGHIEM) {
        double t2;
        NQueensLasVegas ql;
        ql.chayQuayLuiTatDinh(n, t2);
        cout << "\nDoi chieu: quay lui tat dinh tim 1 nghiem mat " << t2
             << " ms (" << ql.so_phep_toan << " phep toan)\n";
    }
}

void goiScriptVePython() {
    cout << "\n=== GOI SCRIPT PYTHON VE DO THI (PNG & PDF) ===\n";
#ifdef _WIN32
    int rc = system("python plot.py");
#else
    int rc = system("python3 plot.py 2>/dev/null || python plot.py");
#endif
    if (rc != 0) {
        cout << "Luu y: Khong goi duoc Python tu dong. Hay chay thu cong: python plot.py\n";
    }
}

int main() {
    cout << "=== CHUONG TRINH THUC NGHIEM N QUAN HAU - GIAI THUAT LAS VEGAS (TIM 1 NGHIEM) ===\n";
    cout << "1. Chay tu dong toan bo (Unit Test -> Sinh bo test -> Do CSV -> Ve do thi PNG/PDF)\n";
    cout << "2. Nhap tay n (den " << MAX_N_LAS_VEGAS << ") va seed de tim 1 nghiem\n";
    cout << "Chon che do (1 hoac 2): ";

    int chon = 1;
    if (!(cin >> chon)) chon = 1;

    if (chon == 2) {
        testThuCong();
    }
    else {
        if (!chayBoKiemThu()) {
            cout << "Bo kiem thu that bai, dung chuong trinh.\n";
            return 1;
        }
        sinhBoTestThucNghiem();
        chayDoThucNghiemCSV();
        goiScriptVePython();
    }
    return 0;
}
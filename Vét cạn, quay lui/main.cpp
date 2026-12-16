#ifdef _MSC_VER
#pragma warning(disable : 4244)
#endif

#include <iostream>
#include <cstdlib>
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
    cout << "\nNhap n (kich thuoc ban co): ";
    if (!(cin >> n) || n < 1) return;

    NQueensSolver solver;
    double t1, t2, t3;
    long long ops1, ops2, ops3;
    vector<int> nghiem1, nghiem2, nghiem3;

    long long kq1 = solver.chayVetCan(n, t1, &ops1, &nghiem1);
    long long kq2 = solver.chayQuayLui(n, t2, &ops2, &nghiem2);
    long long kq3 = solver.chayBitmask(n, t3, &ops3, &nghiem3);

    cout << "\n--- KET QUA DOI CHIEU 3 GIAI THUAT (n = " << n << ") ---\n";
    if (kq1 < 0) cout << "1. Vet can    : N/A (n > " << MAX_N_VET_CAN << ", qua lau)\n";
    else cout << "1. Vet can    : " << kq1 << " nghiem | Thoi gian: " << t1 << " ms | So phep toan: " << ops1 << "\n";
    if (kq2 < 0) cout << "2. Quay lui   : N/A (n > " << MAX_N_QUAY_LUI << ", qua lau)\n";
    else cout << "2. Quay lui   : " << kq2 << " nghiem | Thoi gian: " << t2 << " ms | So phep toan: " << ops2 << "\n";
    if (kq3 < 0) cout << "3. Bitmask    : N/A (n > " << MAX_N_BITMASK << ", qua lau)\n";
    else cout << "3. Bitmask    : " << kq3 << " nghiem | Thoi gian: " << t3 << " ms | So phep toan: " << ops3 << "\n";

    long long dap_an = dapAnChuan(n);
    if (dap_an >= 0) cout << "Dap an chuan  : " << dap_an << "\n";

    const vector<int>& mau = !nghiem3.empty() ? nghiem3 : (!nghiem2.empty() ? nghiem2 : nghiem1);
    if (!mau.empty()) {
        cout << "\nMot nghiem dau tien (hang i dat quan o cot cot[i]):\n   { ";
        for (size_t i = 0; i < mau.size(); i++) cout << mau[i] << (i + 1 < mau.size() ? ", " : " ");
        cout << "}\n";
        inBanCo(mau);
    }
    else if (kq1 == 0 || kq2 == 0 || kq3 == 0) {
        cout << "\nKhong co cach dat nao hop le voi n nay.\n";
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
    cout << "=== CHUONG TRINH THUC NGHIEM BAI TOAN N QUAN HAU (DEM SO NGHIEM) ===\n";
    cout << "1. Chay tu dong toan bo (Unit Test -> Sinh bo test -> Do CSV -> Ve do thi PNG/PDF)\n";
    cout << "2. Nhap tay n de kiem tra truc tiep 3 giai thuat & in mot nghiem\n";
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
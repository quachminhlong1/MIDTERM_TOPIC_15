#ifdef _MSC_VER
#pragma warning(disable : 4244)
#endif

#include <iostream>
#include <cstdlib>
#include "solvers.h"
#include "unit_test.h"
#include "experiment_plot.h"

using namespace std;

void testThuCong() {
    int n;
    long long S;
    cout << "\nNhap so phan tu n: ";
    if (!(cin >> n) || n < 0 || n > 10000) return;
    vector<long long> a(n);
    cout << "Nhap " << n << " so nguyen khong am: ";
    for (int i = 0; i < n; i++) cin >> a[i];
    cout << "Nhap tong muc tieu S: ";
    if (!(cin >> S) || S < 0) return;

    SubsetSumSolver solver;
    double t1, t2, t3;
    long long ops1, ops2, ops3;
    vector<int> ng1, ng2, ng3;

    int kq1 = solver.chayBacktracking(a, S, t1, &ops1, &ng1);
    int kq2 = solver.chayBitsetDP(a, S, t2, &ops2, &ng2);
    int kq3 = solver.chayMITM(a, S, t3, &ops3, &ng3);

    auto trangThai = [](int kq) { return kq == 1 ? "CO NGHIEM" : "VO NGHIEM"; };

    cout << "\n--- KET QUA DOI CHIEU 3 GIAI THUAT (n = " << n << ", S = " << S << ") ---\n";
    if (kq1 < 0) cout << "1. Backtracking : N/A (n > " << MAX_N_BACKTRACKING << ")\n";
    else cout << "1. Backtracking : " << trangThai(kq1) << " | Thoi gian: " << t1 << " ms | So phep toan: " << ops1 << "\n";

    if (kq2 < 0) cout << "2. Bitset DP    : N/A (S > " << MAX_S_BITSET << ")\n";
    else cout << "2. Bitset DP    : " << trangThai(kq2) << " | Thoi gian: " << t2 << " ms | So phep toan: " << ops2 << "\n";

    if (kq3 < 0) cout << "3. MITM         : N/A (n > " << MAX_N_MITM << ")\n";
    else cout << "3. MITM         : " << trangThai(kq3) << " | Thoi gian: " << t3 << " ms | So phep toan: " << ops3 << "\n";

    const vector<int>& mau = !ng3.empty() ? ng3 : (!ng2.empty() ? ng2 : ng1);
    if (!mau.empty()) {
        cout << "\nTap con tim duoc (" << mau.size() << " phan tu):\n   ";
        for (size_t i = 0; i < mau.size(); i++) {
            cout << "a[" << mau[i] << "]=" << a[mau[i]] << (i + 1 < mau.size() ? " + " : "");
        }
        cout << " = " << S << "\n";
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
    cout << "=== CHUONG TRINH THUC NGHIEM BAI TOAN TONG TAP CON (SUBSET SUM) ===\n";
    cout << "1. Chay tu dong toan bo (Unit Test -> Sinh bo test -> Do CSV -> Ve do thi PNG/PDF)\n";
    cout << "2. Nhap tay mang a va tong S de kiem tra truc tiep 3 giai thuat\n";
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
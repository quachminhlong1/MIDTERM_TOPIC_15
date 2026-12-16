#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <random>
#include "solvers.h"

using namespace std;

// Bộ kiểm thử tính đúng đắn (100 test):
// - 16 test biên & phủ định: mảng rỗng, S = 0, test chuẩn có nghiệm / vô nghiệm, vượt ngưỡng
// - 84 test đối chiếu chéo 3 giải thuật và kiểm tra tập nghiệm trên 21 bộ ngẫu nhiên
inline bool chayBoKiemThu() {
    cout << "\n=== BO KIEM THU TINH DUNG (100 test) ===\n";
    int tong = 0, dat = 0;

    auto kiemTra = [&](bool ok, const string& mo_ta) {
        tong++;
        if (ok) dat++;
        else cout << "  [SAI] " << mo_ta << "\n";
    };

    SubsetSumSolver solver;
    double ms;
    long long ops;
    vector<int> nghiem;

    // 1) Trường hợp biên (16 test)
    {
        vector<long long> rong;
        kiemTra(solver.chayBacktracking(rong, 0, ms, &ops, &nghiem) == 1 && nghiem.empty(), "BT: mang rong S=0");
        kiemTra(solver.chayBitsetDP(rong, 0, ms, &ops, &nghiem) == 1 && nghiem.empty(), "DP: mang rong S=0");
        kiemTra(solver.chayMITM(rong, 0, ms, &ops, &nghiem) == 1 && nghiem.empty(), "MITM: mang rong S=0");
        kiemTra(solver.chayBacktracking(rong, 5, ms, &ops, &nghiem) == 0, "BT: mang rong S=5");
        kiemTra(solver.chayBitsetDP(rong, 5, ms, &ops, &nghiem) == 0, "DP: mang rong S=5");
        kiemTra(solver.chayMITM(rong, 5, ms, &ops, &nghiem) == 0, "MITM: mang rong S=5");

        vector<long long> a = { 3, 34, 4, 12, 5, 2 };
        // S = 9 -> có nghiệm (4 + 5)
        kiemTra(solver.chayBacktracking(a, 9, ms, &ops, &nghiem) == 1 && hopLe(a, 9, nghiem), "BT: test chuan S=9");
        kiemTra(solver.chayBitsetDP(a, 9, ms, &ops, &nghiem) == 1 && hopLe(a, 9, nghiem), "DP: test chuan S=9");
        kiemTra(solver.chayMITM(a, 9, ms, &ops, &nghiem) == 1 && hopLe(a, 9, nghiem), "MITM: test chuan S=9");
        // S = 30 -> vô nghiệm
        kiemTra(solver.chayBacktracking(a, 30, ms, &ops, &nghiem) == 0 && nghiem.empty(), "BT: test chuan S=30 vo nghiem");
        kiemTra(solver.chayBitsetDP(a, 30, ms, &ops, &nghiem) == 0 && nghiem.empty(), "DP: test chuan S=30 vo nghiem");
        kiemTra(solver.chayMITM(a, 30, ms, &ops, &nghiem) == 0 && nghiem.empty(), "MITM: test chuan S=30 vo nghiem");

        // Kiểm thử phủ định (4 test)
        kiemTra(!hopLe(a, 9, { 0, 0, 1 }), "hopLe chap nhan chi so trung");
        vector<long long> qua_dai(MAX_N_BACKTRACKING + 1, 1);
        kiemTra(solver.chayBacktracking(qua_dai, 5, ms, &ops, &nghiem) == -1 && ms < 0, "BT phai tu choi n > MAX");
        kiemTra(solver.chayBitsetDP(a, MAX_S_BITSET + 1, ms, &ops, &nghiem) == -1 && ms < 0, "DP phai tu choi S > MAX");
        vector<long long> qua_dai_mitm(MAX_N_MITM + 1, 1);
        kiemTra(solver.chayMITM(qua_dai_mitm, 5, ms, &ops, &nghiem) == -1 && ms < 0, "MITM phai tu choi n > MAX");
    }

    // 2) 21 test ngẫu nhiên x 4 kiểm tra = 84 test (tổng cộng 16 + 84 = 100 test)
    mt19937_64 rng(202605);
    for (int t = 1; t <= 21; t++) {
        int n = 6 + (t % 13);   // n = 6..18
        vector<long long> a(n);
        long long tong_mang = 0;
        for (int i = 0; i < n; i++) {
            a[i] = 1 + static_cast<long long>(rng() % 80);
            tong_mang += a[i];
        }
        long long S = 0;
        if (t % 2 == 1) {
            for (int i = 0; i < n; i++) if (rng() & 1ULL) S += a[i];
        } else {
            S = 1 + static_cast<long long>(rng() % (tong_mang + 50));
        }

        vector<int> ng_bt, ng_dp, ng_mitm;
        int kq_bt = solver.chayBacktracking(a, S, ms, &ops, &ng_bt);
        int kq_dp = solver.chayBitsetDP(a, S, ms, &ops, &ng_dp);
        int kq_mitm = solver.chayMITM(a, S, ms, &ops, &ng_mitm);

        kiemTra(kq_bt == kq_dp && kq_dp == kq_mitm, "3 giai thuat khac ket qua o test #" + to_string(t));
        kiemTra(kq_bt == 1 ? hopLe(a, S, ng_bt) : ng_bt.empty(), "BT: tap nghiem khong hop le o test #" + to_string(t));
        kiemTra(kq_dp == 1 ? hopLe(a, S, ng_dp) : ng_dp.empty(), "DP: tap nghiem khong hop le o test #" + to_string(t));
        kiemTra(kq_mitm == 1 ? hopLe(a, S, ng_mitm) : ng_mitm.empty(), "MITM: tap nghiem khong hop le o test #" + to_string(t));
    }

    cout << "Ket qua: " << dat << "/" << tong << " test dat\n";
    return dat == tong;
}
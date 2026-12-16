#pragma once
#include <iostream>
#include <string>
#include "solvers.h"

using namespace std;

// Bộ kiểm thử tính đúng đắn: 100 test đối chiếu với đáp án chuẩn và đối chiếu chéo
// - n = 1..14: quay lui và bitmask (mỗi n có 5 test)
// - n = 1..10: thêm vét cạn (mỗi n có 3 test)
inline bool chayBoKiemThu() {
    cout << "\n=== BO KIEM THU TINH DUNG (100 test) ===\n";
    int tong = 0, dat = 0;

    auto kiemTra = [&](bool ok, const string& mo_ta) {
        tong++;
        if (ok) dat++;
        else cout << "  [SAI] " << mo_ta << "\n";
    };

    for (int n = 1; n <= 14; n++) {
        NQueensSolver s;
        double t;
        long long ops;
        vector<int> nghiem;
        long long dap_an = dapAnChuan(n);

        long long ql = s.chayQuayLui(n, t, &ops, &nghiem);
        kiemTra(ql == dap_an && ops > 0, "Quay lui sai so nghiem, n = " + to_string(n));
        kiemTra(ql > 0 ? hopLe(nghiem, n) : nghiem.empty(), "Quay lui: nghiem dau tien khong hop le, n = " + to_string(n));

        long long bm = s.chayBitmask(n, t, &ops, &nghiem);
        kiemTra(bm == dap_an && ops > 0, "Bitmask sai so nghiem, n = " + to_string(n));
        kiemTra(bm > 0 ? hopLe(nghiem, n) : nghiem.empty(), "Bitmask: nghiem dau tien khong hop le, n = " + to_string(n));

        kiemTra(ql == bm, "Quay lui khac bitmask, n = " + to_string(n));

        if (n <= 10) {
            long long vc = s.chayVetCan(n, t, &ops, &nghiem);
            kiemTra(vc == dap_an && ops > 0, "Vet can sai so nghiem, n = " + to_string(n));
            kiemTra(vc > 0 ? hopLe(nghiem, n) : nghiem.empty(), "Vet can: nghiem dau tien khong hop le, n = " + to_string(n));
            kiemTra(vc == ql, "Vet can khac quay lui, n = " + to_string(n));
        }
    }

    cout << "Ket qua: " << dat << "/" << tong << " test dat\n";
    return dat == tong;
}
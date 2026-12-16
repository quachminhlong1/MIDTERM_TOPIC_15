#pragma once
#include <iostream>
#include <string>
#include "solvers.h"

using namespace std;

inline bool chayBoKiemThu() {
    cout << "\n=== BO KIEM THU TINH DUNG ===\n";
    int tong = 0, dat = 0;

    auto kiemTra = [&](bool ok, const string& mo_ta) {
        tong++;
        if (ok) dat++;
        else cout << "  [SAI] " << mo_ta << "\n";
    };

    double t;
    vector<int> a, b;

    // 1) n = 1..3: trường hợp biên, Las Vegas và quay lui phải cùng kết luận
    for (int n = 1; n <= 3; n++) {
        NQueensLasVegas lv, ql;
        bool kq_lv = lv.chayLasVegas(n, 1, t, &a);
        bool kq_ql = ql.chayQuayLuiTatDinh(n, t, &b);
        kiemTra(kq_lv == coNghiem(n), "Las Vegas ket luan sai co/khong nghiem, n = " + to_string(n));
        kiemTra(kq_lv == kq_ql, "Las Vegas khac quay lui o truong hop bien, n = " + to_string(n));
    }

    // 2) n = 4..30: nghiệm hợp lệ, tái lập, và khớp quay lui tất định
    for (int n = 4; n <= 30; n++) {
        NQueensLasVegas lv;
        bool ok1 = lv.chayLasVegas(n, 12345, t, &a);
        kiemTra(ok1 && hopLe(a, n) && lv.so_phep_toan > 0, "Las Vegas: nghiem khong hop le, n = " + to_string(n));

        NQueensLasVegas lv2;
        lv2.chayLasVegas(n, 12345, t, &b);
        kiemTra(a == b, "Las Vegas: cung seed ma khac nghiem, n = " + to_string(n));

        if (n <= 20) {
            NQueensLasVegas ql;
            bool ok2 = ql.chayQuayLuiTatDinh(n, t, &b);
            kiemTra(ok2 && hopLe(b, n) && ql.so_phep_toan > 0, "Quay lui tat dinh: nghiem khong hop le, n = " + to_string(n));
        }
    }

    // 3) nhiều seed khác nhau với cùng n
    for (int n : { 8, 50, 100 }) {
        for (unsigned long long seed = 1; seed <= 10; seed++) {
            NQueensLasVegas lv;
            bool ok = lv.chayLasVegas(n, seed, t, &a);
            kiemTra(ok && hopLe(a, n), "Las Vegas: nghiem khong hop le, n = " + to_string(n) + ", seed = " + to_string(seed));
        }
    }

    // 4) n lớn đến 1000 & kiểm thử phủ định
    for (int n : { 200, 300, 500, 750, 1000 }) {
        NQueensLasVegas lv;
        bool ok = lv.chayLasVegas(n, 2026, t, &a);
        kiemTra(ok && hopLe(a, n), "Las Vegas: nghiem khong hop le, n = " + to_string(n));
        NQueensLasVegas lv2;
        lv2.chayLasVegas(n, 2026, t, &b);
        kiemTra(a == b, "Las Vegas: cung seed ma khac nghiem, n = " + to_string(n));
    }
    {
        NQueensLasVegas lv;
        vector<int> hop_le_sai(1000, 0);
        kiemTra(!hopLe(hop_le_sai, 1000), "hopLe chap nhan cach dat sai");
        kiemTra(!lv.chayLasVegas(0, 1, t, &a) && t < 0, "n = 0 phai bi tu choi");
        kiemTra(!lv.chayLasVegas(1001, 1, t, &a) && t < 0, "n = 1001 phai bi tu choi");
    }

    cout << "Ket qua: " << dat << "/" << tong << " test dat\n";
    return dat == tong;
}
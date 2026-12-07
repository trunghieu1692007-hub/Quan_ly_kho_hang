// KiemKe.cpp - Kiem ke kho
#include "13.KiemKe.h"
#include <iomanip>

void khoiTaoPhienKiemKe(PhienKiemKe& p, int sucChua) {
    if (sucChua < 1) sucChua = 1;
    p.ds = new DongKiemKe[sucChua];
    p.soDong = 0;
    p.sucChua = sucChua;
}

int timDongKiemKe(const PhienKiemKe& p, const string& maHang) {
    for (int i = 0; i < p.soDong; ++i)
        if (p.ds[i].maHang == maHang) return i;
    return -1;
}

bool ghiSoDem(PhienKiemKe& p, const MatHang& mh, int soThucTe) {
    int i = timDongKiemKe(p, mh.maHang);
    if (i == -1) {
        if (p.soDong == p.sucChua) return false;
        i = p.soDong++;
        p.ds[i].maHang = mh.maHang;
        p.ds[i].tenHang = mh.tenHang;
        p.ds[i].donGia = mh.donGia;
    }
    p.ds[i].soMay = mh.soLuongTon;
    p.ds[i].soThucTe = soThucTe;
    return true;
}

int chenhLech(const DongKiemKe& d) { return d.soThucTe - d.soMay; }

int soDongLech(const PhienKiemKe& p) {
    int dem = 0;
    for (int i = 0; i < p.soDong; ++i)
        if (chenhLech(p.ds[i]) != 0) dem++;
    return dem;
}

void inBienBanKiemKe(const PhienKiemKe& p) {
    if (p.soDong == 0) { cout << ">> Chua dem mat hang nao.\n"; return; }
    long long giaTriThieu = 0, giaTriThua = 0;
    cout << "\n" << string(33, '=') << " BIEN BAN KIEM KE " << string(33, '=') << "\n";
    cout << left << setw(10) << "Ma" << setw(28) << "Ten hang" << right << setw(8) << "May"
         << setw(10) << "Thuc te" << setw(10) << "Lech" << setw(18) << "Gia tri lech" << "  KQ\n";
    for (int i = 0; i < p.soDong; ++i) {
        const DongKiemKe& d = p.ds[i];
        int lech = chenhLech(d);
        long long giaTri = (long long)lech * d.donGia;
        if (lech < 0) giaTriThieu += -giaTri;
        if (lech > 0) giaTriThua += giaTri;
        cout << left << setw(10) << d.maHang << setw(28) << d.tenHang.substr(0, 27)
             << right << setw(8) << d.soMay << setw(10) << d.soThucTe
             << setw(10) << (lech > 0 ? "+" + to_string(lech) : to_string(lech))
             << setw(18) << giaTri << "  "
             << (lech == 0 ? "Khop" : (lech < 0 ? "Thieu" : "Thua")) << "\n";
    }
    cout << string(84, '-') << "\n";
    cout << "Da dem: " << p.soDong << " mat hang, khop: " << p.soDong - soDongLech(p)
         << ", lech: " << soDongLech(p) << "\n";
    cout << "Gia tri thieu: " << giaTriThieu << " | Gia tri thua: " << giaTriThua << "\n";
}

void giaiPhongPhienKiemKe(PhienKiemKe& p) {
    delete[] p.ds;
    p.ds = nullptr;
    p.soDong = p.sucChua = 0;
}

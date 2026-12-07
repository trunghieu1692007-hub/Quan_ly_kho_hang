// KiemKe.h - Chuc nang 9: Kiem ke kho (so dem thuc te so voi so lieu tren may)
#pragma once
#include "1.CauTruc.h"

struct DongKiemKe {
    string maHang;
    string tenHang;
    long long donGia;
    int soMay;       // ton tren may luc dem
    int soThucTe;    // so dem duoc
};

// Bien ban kiem ke: mang dong, moi mat hang toi da 1 dong
struct PhienKiemKe {
    DongKiemKe* ds;
    int soDong;
    int sucChua;
};

void khoiTaoPhienKiemKe(PhienKiemKe& p, int sucChua);
int timDongKiemKe(const PhienKiemKe& p, const string& maHang);     // -1 neu chua dem
// Ghi so dem cua mot mat hang; dem lai thi ghi de so cu. false neu bien ban day
bool ghiSoDem(PhienKiemKe& p, const MatHang& mh, int soThucTe);
int chenhLech(const DongKiemKe& d);                                // thuc te - may
int soDongLech(const PhienKiemKe& p);
void inBienBanKiemKe(const PhienKiemKe& p);
void giaiPhongPhienKiemKe(PhienKiemKe& p);


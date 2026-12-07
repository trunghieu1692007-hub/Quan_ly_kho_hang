// HangDoiYeuCau.cpp - Hang doi yeu cau xuat bang mang vong
#include "15.HangDoiYeuCau.h"
#include <fstream>
#include <iomanip>

void khoiTaoHangDoiYeuCau(HangDoiYeuCau& q) {
    q.dau = 0;
    q.soPhanTu = 0;
}

bool hangDoiYeuCauRong(const HangDoiYeuCau& q) { return q.soPhanTu == 0; }
bool hangDoiYeuCauDay(const HangDoiYeuCau& q) { return q.soPhanTu == MAX_YEU_CAU; }

bool themYeuCau(HangDoiYeuCau& q, const YeuCauXuat& yc) {
    if (hangDoiYeuCauDay(q)) return false;
    int cuoi = (q.dau + q.soPhanTu) % MAX_YEU_CAU;
    q.a[cuoi] = yc;
    q.soPhanTu++;
    return true;
}

YeuCauXuat* xemYeuCauDau(HangDoiYeuCau& q) {
    if (hangDoiYeuCauRong(q)) return nullptr;
    return &q.a[q.dau];
}

bool layYeuCauDau(HangDoiYeuCau& q, YeuCauXuat& yc) {
    if (hangDoiYeuCauRong(q)) return false;
    yc = q.a[q.dau];
    q.dau = (q.dau + 1) % MAX_YEU_CAU;
    q.soPhanTu--;
    return true;
}

bool coMaYeuCau(const HangDoiYeuCau& q, const string& maYeuCau) {
    for (int i = 0; i < q.soPhanTu; ++i)
        if (q.a[(q.dau + i) % MAX_YEU_CAU].maYeuCau == maYeuCau) return true;
    return false;
}

void inHangDoiYeuCau(const HangDoiYeuCau& q) {
    if (hangDoiYeuCauRong(q)) { cout << ">> Khong co yeu cau nao dang cho.\n"; return; }
    cout << "\n---- HANG DOI YEU CAU XUAT (" << q.soPhanTu << "/" << MAX_YEU_CAU << ") ----\n";
    cout << left << setw(5) << "STT" << setw(12) << "Ma YC" << setw(10) << "Ma hang"
         << setw(10) << "So luong" << "Ngay\n";
    for (int i = 0; i < q.soPhanTu; ++i) {
        const YeuCauXuat& yc = q.a[(q.dau + i) % MAX_YEU_CAU];
        cout << left << setw(5) << i + 1 << setw(12) << yc.maYeuCau << setw(10) << yc.maHang
             << setw(10) << yc.soLuong
             << yc.ngayYeuCau.date << "/" << yc.ngayYeuCau.month << "/" << yc.ngayYeuCau.year << "\n";
    }
}

bool luuHangDoiYeuCau(const HangDoiYeuCau& q, const string& tenFile) {
    ofstream f(tenFile);
    if (!f) return false;
    for (int i = 0; i < q.soPhanTu; ++i) {
        const YeuCauXuat& yc = q.a[(q.dau + i) % MAX_YEU_CAU];
        f << yc.maYeuCau << " " << yc.maHang << " " << yc.soLuong << " "
          << yc.ngayYeuCau.date << " " << yc.ngayYeuCau.month << " " << yc.ngayYeuCau.year << "\n";
    }
    return true;
}

bool docHangDoiYeuCau(HangDoiYeuCau& q, const string& tenFile) {
    khoiTaoHangDoiYeuCau(q);
    ifstream f(tenFile);
    if (!f) return false;            // chua co file: hang doi rong
    YeuCauXuat yc;
    while (f >> yc.maYeuCau >> yc.maHang >> yc.soLuong
             >> yc.ngayYeuCau.date >> yc.ngayYeuCau.month >> yc.ngayYeuCau.year) {
        if (!themYeuCau(q, yc)) break;
    }
    return true;
}

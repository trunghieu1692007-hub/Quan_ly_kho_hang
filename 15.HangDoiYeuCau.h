// HangDoiYeuCau.h - Chuc nang 11: Hang doi yeu cau xuat cho (hang doi bang mang vong)
#pragma once
#include "1.CauTruc.h"

const int MAX_YEU_CAU = 100;

struct YeuCauXuat {
    string maYeuCau;
    string maHang;
    int soLuong;
    ngay ngayYeuCau;
};

// Hang doi mang vong: dau = vi tri phan tu dau, soPhanTu = so yeu cau dang cho.
// Vi tri cuoi = (dau + soPhanTu) % MAX_YEU_CAU, quay vong ve 0 khi het mang.
struct HangDoiYeuCau {
    YeuCauXuat a[MAX_YEU_CAU];
    int dau;
    int soPhanTu;
};

void khoiTaoHangDoiYeuCau(HangDoiYeuCau& q);
bool hangDoiYeuCauRong(const HangDoiYeuCau& q);
bool hangDoiYeuCauDay(const HangDoiYeuCau& q);
bool themYeuCau(HangDoiYeuCau& q, const YeuCauXuat& yc);   // enqueue, false neu day
YeuCauXuat* xemYeuCauDau(HangDoiYeuCau& q);                 // peek, nullptr neu rong
bool layYeuCauDau(HangDoiYeuCau& q, YeuCauXuat& yc);        // dequeue
bool coMaYeuCau(const HangDoiYeuCau& q, const string& maYeuCau);
void inHangDoiYeuCau(const HangDoiYeuCau& q);

// Luu / doc hang doi ra file van ban (moi dong 1 yeu cau, theo thu tu den)
bool luuHangDoiYeuCau(const HangDoiYeuCau& q, const string& tenFile);
bool docHangDoiYeuCau(HangDoiYeuCau& q, const string& tenFile);

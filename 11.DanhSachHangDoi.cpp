// 11.DanhSachHangDoi.cpp - Mang dong sap xep cac hang doi lo, tim bang tim kiem nhi phan
// Vi sao: chuong trinh can tim hang doi cua mot mat hang moi lan nhap/xuat.
// Mang giu thu tu theo ma nen tim nhanh bang tim nhi phan; mang tu tang gap doi khi day.
#include "11.DanhSachHangDoi.h"

// Muc dich: tao danh sach rong.
void khoiTaoDanhSachHangDoi(DanhSachHangDoi& ds) {
    ds.a = nullptr;
    ds.soLuong = 0;
    ds.sucChua = 0;
}

// Ham noi bo: tim vi tri dau tien co maHang >= khoa (tim nhi phan).
static int viTriChen(const DanhSachHangDoi& ds, const string& maHang) {
    int trai = 0, phai = ds.soLuong;            // tim trong [trai, phai)
    while (trai < phai) {
        int giua = trai + (phai - trai) / 2;
        if (ds.a[giua].maHang < maHang) trai = giua + 1;
        else phai = giua;
    }
    return trai;
}

// Muc dich: tim chi so hang doi cua mat hang. Ra: chi so, -1 neu khong co.
int timHangDoiTheoMa(const DanhSachHangDoi& ds, const string& maHang) {
    int i = viTriChen(ds, maHang);
    if (i < ds.soLuong && ds.a[i].maHang == maHang) return i;
    return -1;
}

// Ham noi bo: gap doi suc chua (chep sang mang moi).
static void moRong(DanhSachHangDoi& ds) {
    int sucChuaMoi = (ds.sucChua == 0) ? 16 : ds.sucChua * 2;
    QuanLyLo* moi = new QuanLyLo[sucChuaMoi];
    for (int i = 0; i < ds.soLuong; i++) moi[i] = ds.a[i];   // chep con tro hang doi, khong chep node
    delete[] ds.a;
    ds.a = moi;
    ds.sucChua = sucChuaMoi;
}

// Muc dich: tra ve chi so hang doi cua mat hang, tao moi (chen dung thu tu) neu chua co.
// Luu y: sau khi goi, chi so cu cua cac phan tu phia sau co the doi.
int timHoacTaoHangDoi(DanhSachHangDoi& ds, const string& maHang) {
    int i = viTriChen(ds, maHang);
    if (i < ds.soLuong && ds.a[i].maHang == maHang) return i;
    if (ds.soLuong == ds.sucChua) moRong(ds);
    for (int j = ds.soLuong; j > i; j--) ds.a[j] = ds.a[j - 1];  // dich sang phai 1 o
    ds.a[i].maHang = maHang;
    khoiTaoHangDoi(ds.a[i].hangDoi);
    ds.soLuong++;
    return i;
}

// Muc dich: tim hang doi dang chua lo co maLo.
int timHangDoiChuaLo(DanhSachHangDoi& ds, const string& maLo) {
    for (int i = 0; i < ds.soLuong; i++)
        if (timLoTheoMa(ds.a[i].hangDoi, maLo) != nullptr) return i;
    return -1;
}

// Muc dich: giai phong moi hang doi va mang.
void giaiPhongDanhSachHangDoi(DanhSachHangDoi& ds) {
    for (int i = 0; i < ds.soLuong; i++) giaiPhongHangDoi(ds.a[i].hangDoi);
    delete[] ds.a;
    khoiTaoDanhSachHangDoi(ds);
}

// 11.DanhSachHangDoi.h - Quan ly cac hang doi lo FIFO, moi mat hang mot hang doi
// Mang dong tu cai (sach muc 3.2), luon giu SAP XEP tang dan theo maHang
// de tim bang tim kiem nhi phan (muc 6.1.2). Thay cho std::vector truoc day.
#pragma once
#include "3.XuatKhoFIFO.h"

struct QuanLyLo {
    string maHang;
    HangDoiLo hangDoi;
};

struct DanhSachHangDoi {
    QuanLyLo* a;     // mang cap phat dong
    int soLuong;     // so phan tu dang dung
    int sucChua;     // kich thuoc mang da cap phat
};

void khoiTaoDanhSachHangDoi(DanhSachHangDoi& ds);
int timHangDoiTheoMa(const DanhSachHangDoi& ds, const string& maHang);   // -1 neu khong co
int timHoacTaoHangDoi(DanhSachHangDoi& ds, const string& maHang);        // tra ve chi so
// Tim lo theo ma trong MOI hang doi; tra ve chi so hang doi, -1 neu khong co
int timHangDoiChuaLo(DanhSachHangDoi& ds, const string& maLo);
void giaiPhongDanhSachHangDoi(DanhSachHangDoi& ds);

// XuatKhoFIFO.h - Chuc nang 2: Xuat kho FIFO cho hang co han su dung (queue cac lo)
#pragma once
#include "1.CauTruc.h"

struct NodeLo {
    LoHang data;
    NodeLo* next;
};

// Moi mat hang co han su dung giu mot hang doi cac lo, lo nhap truoc o dau hang
struct HangDoiLo {
    NodeLo* front;
    NodeLo* rear;
    int soLo;
};

void khoiTaoHangDoi(HangDoiLo& q);
bool hangDoiRong(const HangDoiLo& q);
void nhapLoVaoHangDoi(HangDoiLo& q, const LoHang& lo);  // enqueue o cuoi
LoHang* xemLoXuatTruoc(HangDoiLo& q);                   // peek, nullptr neu rong
bool boLoKhoiHangDoi(HangDoiLo& q, LoHang& lo);         // dequeue, tra lo ra qua tham so

// Xuat soLuongCanXuat tu cac lo dau hang; lo het hang thi bi lay ra khoi hang doi.
// Tra ve so luong thuc te xuat duoc (nho hon soLuongCanXuat neu ton khong du).
int xuatKhoFIFO(HangDoiLo& q, int soLuongCanXuat);
int tongTonHangDoi(const HangDoiLo& q);
void inHangDoi(const HangDoiLo& q);
void giaiPhongHangDoi(HangDoiLo& q);

// ----- Bo sung cho hoan tac phieu -----
// Tra lai so luong cua mot lo ve DAU hang doi (lo nay da bi xuat truoc do).
// Neu lo dau hang trung maLo thi cong them so luong, nguoc lai chen node moi vao dau.
void traLoVeDauHangDoi(HangDoiLo& q, const LoHang& lo);
// Tim va go lo co maLo khoi hang doi (o bat ky vi tri nao). false neu khong co.
bool goLoTheoMa(HangDoiLo& q, const string& maLo, LoHang& lo);
// Tim lo theo ma, nullptr neu khong co.
LoHang* timLoTheoMa(HangDoiLo& q, const string& maLo);

// ----- Nang cap -----
// Xuat thu: in cac lo se bi lay neu xuat soLuong, KHONG thay doi hang doi.
// Ra: so luong co the xuat; soLoDung = so lo se bi lay (qua tham so).
int xuatThuFIFO(const HangDoiLo& q, int soLuong, int& soLoDung);

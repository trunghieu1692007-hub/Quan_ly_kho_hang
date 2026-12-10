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
int xuatKhoFEFO(HangDoiLo& q, int soLuongCanXuat);
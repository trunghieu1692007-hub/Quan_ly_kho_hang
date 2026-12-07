// XepChong.h - Chuc nang 3: Xep chong pallet, container (LIFO) bang stack
#pragma once
#include "1.CauTruc.h"

struct NodePallet {
    Pallet data;
    NodePallet* next;
};

// Mot chong tai o [day][ke] cua kho; pallet tren dinh co tang lon nhat
struct ChongPallet {
    NodePallet* top;
    int soPallet;
    int soTangToiDa;
};

void khoiTaoChong(ChongPallet& st, int soTangToiDa);
bool chongRong(const ChongPallet& st);
bool chongDay(const ChongPallet& st);
bool xepLenChong(ChongPallet& st, const Pallet& p);   // push, tu gan tang = soPallet (tinh tu 0, khop SoDoKho)
bool layRaKhoiChong(ChongPallet& st, Pallet& p);      // pop, tra pallet tren dinh qua tham so
Pallet* xemDinhChong(ChongPallet& st);                // peek
void inChong(const ChongPallet& st);
void giaiPhongChong(ChongPallet& st);
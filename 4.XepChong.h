// XepChong.h - Chuc nang 3: Xep chong pallet, container (LIFO) bang stack
#pragma once
#include "1.CauTruc.h"

struct NodePallet {
    Pallet data;
    NodePallet* next;
};

// Mot chong tai o [day][ke] cua kho; pallet tren dinh co tang lon nhat (0-based: 0 .. soTangToiDa - 1)
struct ChongPallet {
    NodePallet* top = nullptr;
    int soPallet = 0;
    int soTangToiDa = 0;
};

// Quan ly nhieu chong trong mot kho: moi vi tri [day][ke] la mot ChongPallet doc lap
struct HeThongChong {
    int soDay = 0;
    int soKe = 0;
    int soTangToiDa = 0;
    ChongPallet** chong = nullptr; // mang 2 chieu dong [soDay][soKe]
};

// Thao tac tren 1 chong don le (stack LIFO)
void khoiTaoChong(ChongPallet& st, int soTangToiDa);
bool chongRong(const ChongPallet& st);
bool chongDay(const ChongPallet& st);
bool xepLenChong(ChongPallet& st, const Pallet& p);   // push, tu gan tang = soPallet (0-based)
bool layRaKhoiChong(ChongPallet& st, Pallet& p);      // pop, tra pallet tren dinh qua tham so
Pallet* xemDinhChong(ChongPallet& st);                // peek
void inChong(const ChongPallet& st);
void giaiPhongChong(ChongPallet& st);

// Thao tac tren he thong nhieu chong cua 1 kho
void khoiTaoHeThongChong(HeThongChong& ht, int soDay, int soKe, int soTangToiDa);
bool viTriChongHopLe(const HeThongChong& ht, int day, int ke);
bool xepVaoChong(HeThongChong& ht, int day, int ke, Pallet& p);      // push vao chong [day][ke], tu gan day/ke/tang
bool xepTuDongVaoKho(HeThongChong& ht, Pallet& p);                   // tu tim chong chua day dau tien va push
bool layRaTuChong(HeThongChong& ht, int day, int ke, Pallet& p);     // pop dinh chong [day][ke]
Pallet* xemDinhChongTai(HeThongChong& ht, int day, int ke);          // peek dinh chong [day][ke]
int tongSoPallet(const HeThongChong& ht);
void inChongTai(const HeThongChong& ht, int day, int ke);
void inTatCaChong(const HeThongChong& ht);
void giaiPhongHeThongChong(HeThongChong& ht);
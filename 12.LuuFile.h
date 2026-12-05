// 12.LuuFile.h - Doc / ghi toan bo kho ra file van ban (.txt)
// Moi dong 1 ban ghi, cac truong cach nhau boi dau '|'.
#pragma once
#include "11.KhoTong.h"

// Ten file trong thu muc du lieu (vd "data/")
// kho.txt      : KHO|ma|ten|diaChi|soDay|soKe|soTang  (dong dau = kho chinh)
//                TUYEN|nguon|dich|khoangCach
// mathang.txt  : ma|ten|dvt|donGia|coHSD(0/1)|tonToiThieu|soLuongTon
// lo.txt       : maLo|maHang|soLuong|d|m|y nhap|d|m|y han   (dung thu tu FIFO)
// pallet.txt   : maPallet|maLo|soLuong|trongLuong|day|ke   (tu day chong len dinh)
// lichsu.txt   : maPhieu|maLo|maKho|maKhoDich|loai|d|m|y|soLuong|daHoanTac(0/1)

int tachTruong(const string& dong, string truong[], int toiDa);   // tach theo '|'
bool docKhoTuFile(KhoTong& kt, const string& thuMuc);   // false neu thieu kho.txt
bool ghiKhoRaFile(const KhoTong& kt, const string& thuMuc);

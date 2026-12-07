// CanhBao.h - Chuc nang 5: Canh bao sap het han, ton kho thap (khong luu bang, quet khi can)
#pragma once
#include "1.CauTruc.h"
#include "2.QuanLyMatHang.h"
#include "3.XuatKhoFIFO.h"

int soNgayDenHan(const ngay& homNay, const ngay& han);                    // am neu da qua han
bool sapHetHan(const LoHang& lo, const ngay& homNay, int soNgayCanhBao);  // false neu lo khong co han dung
bool daHetHan(const LoHang& lo, const ngay& homNay);
bool tonThap(const MatHang& mh);                                          // soLuongTon < mucTonToiThieu

// In cac lo sap/da het han cua mot hang doi (khong in lo an toan); tra ve so lo duoc canh bao
int quetCanhBaoHetHan(const HangDoiLo& q, const ngay& homNay, int soNgayCanhBao);
void inTieuDeCanhBaoHetHan();
void quetCanhBaoTonThap(const CayMatHang& cay);
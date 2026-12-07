// ViTriLuuTru.h - Chuc nang 4: Vi tri luu tru (day, ke, tang) bang mang 3 chieu
#pragma once
#include "1.CauTruc.h"

const int MAX_DAY  = 10;
const int MAX_KE   = 10;
const int MAX_TANG = 5;

// Mang 3 chieu: o [day][ke][tang] chua ma pallet, "" neu o trong (chi so tinh tu 0)
struct SoDoKho {
    string maKho;
    int soDay, soKe, soTang;
    string o[MAX_DAY][MAX_KE][MAX_TANG];
};

void khoiTaoSoDo(SoDoKho& sd, const Kho& kho);
bool oHopLe(const SoDoKho& sd, int day, int ke, int tang);
bool oTrong(const SoDoKho& sd, int day, int ke, int tang);
bool timOTrong(const SoDoKho& sd, int& day, int& ke, int& tang);          // o trong dau tien
bool datPallet(SoDoKho& sd, int day, int ke, int tang, const string& maPallet);
bool giaiPhongO(SoDoKho& sd, int day, int ke, int tang);
bool timViTriPallet(const SoDoKho& sd, const string& maPallet, int& day, int& ke, int& tang);
int demOTrong(const SoDoKho& sd);
int demODaDung(const SoDoKho& sd);
void inSoDo(const SoDoKho& sd);

// ----- Nang cap -----
// In so do dang luoi: moi hang la mot day, moi cot la mot ke, o ghi so tang da dung; kem % lap day
void inSoDoLuoi(const SoDoKho& sd);

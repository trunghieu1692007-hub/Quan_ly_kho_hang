// DieuChuyen.h - Chuc nang 8: Dieu chuyen giua nhieu kho (do thi + duong di ngan nhat Dijkstra)
#pragma once
#include "1.CauTruc.h"

const int MAX_KHO = 20;

// Danh sach ke: moi canh la mot tuyen van chuyen (do thi vo huong)
struct CanhKe {
    int dich;           // chi so kho dich
    double trongSo;     // khoang cach (km)
    CanhKe* next;
};

struct DoThiKho {
    Kho dsKho[MAX_KHO]; // dinh cua do thi
    CanhKe* ke[MAX_KHO];
    int soKho;
};

void khoiTaoDoThi(DoThiKho& g);
bool themKhoVaoDoThi(DoThiKho& g, const Kho& kho);
int chiSoKho(const DoThiKho& g, const string& maKho);                         // -1 neu khong co
bool themTuyen(DoThiKho& g, const string& nguon, const string& dich, double khoangCach); // them ca hai chieu

// Duong di ngan nhat tu kho nguon den kho dich.
// duongDi[] chua ma cac kho theo thu tu di qua, soDinh la so kho tren duong di.
bool timDuongNganNhat(const DoThiKho& g, const string& nguon, const string& dich,
                      string duongDi[], int& soDinh, double& tongKhoangCach);
void inDoThi(const DoThiKho& g);
void giaiPhongDoThi(DoThiKho& g);

// ----- Nang cap -----
// In bang khoang cach ngan nhat tu kho nguon den moi kho khac (kem duong di)
void inBangKhoangCach(const DoThiKho& g, const string& nguon);
// Tim kho gan nguon nhat trong cac kho duoc phep (duocChon[i] = true). Tra ve chi so dinh, -1 neu khong co.
int timKhoGanNhat(const DoThiKho& g, const string& nguon, const bool duocChon[], double& khoangCach);

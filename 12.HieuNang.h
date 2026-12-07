// 12.HieuNang.h - Do va so sanh hieu nang cac CTDL / thuat toan tren du lieu lon
#pragma once
#include "2.QuanLyMatHang.h"
#include "7.SapXepTimKiem.h"

// Chay bo do: sinh n mat hang ngau nhien (n = 1.000 / 10.000 / 100.000 hoac tu nhap),
// so sanh: tim theo ma (AVL vs tuan tu), sap xep (quick sort vs chen), tim tren mang da sap (nhi phan vs tuan tu).
void chayDoHieuNang();

// Ham phu: sap xep chen tang dan theo ma.
void sapXepChenTheoMa(MatHang a[], int n);
// Tim tuan tu theo ma. Tra ve chi so hoac -1.
int timTuanTuTheoMa(const MatHang a[], int n, const string& maHang);
// Sinh n mat hang ma khong trung, thu tu ngau nhien (seed co dinh de ket qua lap lai duoc).
void sinhMatHangNgauNhien(MatHang a[], int n, unsigned int seed);

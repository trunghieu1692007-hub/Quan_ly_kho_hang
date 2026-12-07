// SapXepTimKiem.h - Chuc nang 6: Sap xep va tim kiem ton kho (thuat toan sap xep + tim nhi phan)
#pragma once
#include "1.CauTruc.h"

// Sap xep mang mat hang (lay mang tu layTatCaMatHang trong MatHang.h)
void sapXepTheoMa(MatHang a[], int n);              // tang dan theo maHang (de tim nhi phan)
void sapXepTheoTen(MatHang a[], int n);
void sapXepTheoTon(MatHang a[], int n);             // giam dan theo soLuongTon
void sapXepTheoDonGia(MatHang a[], int n);

// Tim nhi phan tren mang DA sap xep tang dan theo maHang; tra ve chi so hoac -1
int timNhiPhanTheoMa(const MatHang a[], int n, const string& maHang);
// Tim tuyen tinh theo ten (mang chua can sap xep)
int timTheoTen(const MatHang a[], int n, const string& tenHang);

void inMangMatHang(const MatHang a[], int n);

// ----- Nang cap -----
// In k mat hang co gia tri ton (soLuongTon x donGia) cao nhat. Mang a bi doi thu tu.
void inTopGiaTriTon(MatHang a[], int n, int k);
